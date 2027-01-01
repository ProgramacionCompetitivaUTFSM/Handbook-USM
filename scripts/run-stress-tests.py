"""Build and run the stress tests in stress-tests/.

Each test is a .cpp file with a main that compares code from content/
against a brute force on random inputs. The tests are built with the
address and undefined-behavior sanitizers and with _GLIBCXX_DEBUG, so an
out-of-bounds access or a signed overflow fails the test too.
"""
import argparse
import os
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor

FLAGS = [
    "-std=c++17", "-O1", "-g",
    "-fsanitize=address,undefined", "-fno-sanitize-recover=all",
    "-D_GLIBCXX_DEBUG",
]
# Many structures in the handbook allocate nodes with `new` and never free
# them, which is fine in a contest. Leak reports would hide real failures.
# The memory limit stops a test that allocates without end before it takes
# the machine down.
MEMORY_LIMIT_MB = 2048
RUN_ENV = {
    "ASAN_OPTIONS": f"detect_leaks=0:hard_rss_limit_mb={MEMORY_LIMIT_MB}",
    "UBSAN_OPTIONS": "print_stacktrace=1",
}
# Each job can use up to the memory limit above, so the default stays low.
DEFAULT_JOBS = min(2, os.cpu_count() or 1)


def run_one(test, root, prelude, workdir, timeout):
    source = os.path.join(root, "stress-tests", test)
    binary = os.path.join(workdir, test.replace("/", "__") + ".bin")
    build = subprocess.run(
        [
            os.environ.get("CXX", "g++"), *FLAGS,
            "-include", prelude,
            "-I", os.path.join(root, "content"),
            "-I", os.path.join(root, "stress-tests"),
            source, "-o", binary,
        ],
        capture_output=True, text=True,
    )
    if build.returncode != 0:
        errors = [line for line in build.stderr.splitlines() if " error: " in line]
        return test, "does not build", "\n".join(errors[:10]), 0.0
    start = time.time()
    try:
        run = subprocess.run(
            [binary], capture_output=True, text=True, timeout=timeout,
            env={**os.environ, **RUN_ENV},
        )
    except subprocess.TimeoutExpired:
        return test, f"timed out after {timeout} s", "", float(timeout)
    elapsed = time.time() - start
    if run.returncode != 0:
        output = (run.stdout + run.stderr).strip().splitlines()
        return test, f"exit code {run.returncode}", "\n".join(output[:25]), elapsed
    return test, None, "", elapsed


def main():
    root = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("filters", nargs="*", help="run only the tests whose path contains one of these")
    parser.add_argument("--timeout", type=int, default=120, help="seconds for each test (default 120)")
    parser.add_argument("--jobs", type=int, default=DEFAULT_JOBS, help=f"tests built and run at once (default {DEFAULT_JOBS})")
    args = parser.parse_args()

    tests_dir = os.path.join(root, "stress-tests")
    tests = sorted(
        os.path.relpath(os.path.join(folder, name), tests_dir)
        for folder, _, names in os.walk(tests_dir)
        for name in names
        if name.endswith(".cpp")
    )
    if args.filters:
        tests = [t for t in tests if any(f in t for f in args.filters)]
    if not tests:
        print("No tests match.")
        sys.exit(1)

    template = open(os.path.join(root, "content", "general", "templates", "template.cpp"), newline="").read()
    with tempfile.TemporaryDirectory() as workdir:
        prelude = os.path.join(workdir, "template-without-main.h")
        with open(prelude, "w") as out:
            out.write(template[template.index("*/") + 2 : template.index("int main(")])
        with ThreadPoolExecutor(args.jobs) as pool:
            results = list(pool.map(lambda t: run_one(t, root, prelude, workdir, args.timeout), tests))

    failures = 0
    for test, problem, detail, elapsed in results:
        if problem is None:
            print(f"PASS  {test} ({elapsed:.1f} s)")
            continue
        failures += 1
        print(f"FAIL  {test}: {problem}")
        for line in detail.splitlines():
            print("      " + line)
    print(f"{len(results) - failures} of {len(results)} tests passed")
    sys.exit(1 if failures else 0)


if __name__ == "__main__":
    main()
