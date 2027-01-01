"""Compile every .cpp file in content/ the way a contestant would use it.

Each file is compiled after the template (without its main) and after the
files its `*Requires:*` line names. Templates are instantiated with the code
in scripts/compile-check.yaml, because g++ does not check a template body
that nobody uses.
"""
import argparse
import os
import re
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

import yaml

TEMPLATE = "general/templates/template.cpp"
FLAGS = ["-std=c++17", "-Wall", "-Wextra", "-fsyntax-only"]
REQUIRES_LINE = re.compile(r"\*Requires:\*(.*)")
CPP_PATH = re.compile(r"[\w./-]+\.cpp")
TOP_LEVEL_TEMPLATE = re.compile(r"^template\s*<", re.MULTILINE)


def header_comment(source):
    source = source.lstrip()
    if not source.startswith("/*") or "*/" not in source:
        return ""
    return source[: source.index("*/")]


def direct_requires(source):
    found = []
    for line in header_comment(source).splitlines():
        match = REQUIRES_LINE.search(line)
        if match:
            found += CPP_PATH.findall(match.group(1))
    return found


class Content:
    def __init__(self, root):
        self.root = root
        self.files = sorted(
            os.path.relpath(os.path.join(folder, name), root)
            for folder, _, names in os.walk(root)
            for name in names
            if name.endswith(".cpp")
        )
        self.source = {f: open(os.path.join(root, f), newline="").read() for f in self.files}
        self.requires = {f: direct_requires(self.source[f]) for f in self.files}

    def closure(self, files):
        """The given files and everything they require, each once, dependencies first."""
        order, state = [], {}

        def visit(f, chain):
            if state.get(f) == "done":
                return
            if state.get(f) == "open":
                raise ValueError("Requires cycle: " + " -> ".join(chain + [f]))
            state[f] = "open"
            for dep in self.requires[f]:
                visit(dep, chain + [f])
            state[f] = "done"
            order.append(f)

        for f in files:
            visit(f, [])
        return order


def config_problems(content, config):
    problems = []
    for f in content.files:
        for dep in content.requires[f]:
            if dep not in content.source:
                problems.append(f"{f}: Requires names {dep}, which is not in content/")
    for section in ("known_failures", "instantiations"):
        for f in config[section]:
            if f not in content.source:
                problems.append(f"compile-check.yaml: {section} names {f}, which is not in content/")
    for group in config["together"]:
        for f in group:
            if f not in content.source:
                problems.append(f"compile-check.yaml: together names {f}, which is not in content/")
    for f, entry in config["instantiations"].items():
        for dep in entry.get("uses", []):
            if dep not in content.source:
                problems.append(f"compile-check.yaml: {f} uses {dep}, which is not in content/")
    for f in content.files:
        if f == TEMPLATE or f in config["instantiations"]:
            continue
        if TOP_LEVEL_TEMPLATE.search(content.source[f]):
            problems.append(f"{f}: has a template but no entry under instantiations in compile-check.yaml")
    return problems


def translation_unit(content, config, f, prelude):
    if f == TEMPLATE:
        return f'#include "{os.path.join(content.root, f)}"\n'
    entry = config["instantiations"].get(f, {})
    includes = content.closure([f] + entry.get("uses", []))
    lines = [f'#include "{prelude}"']
    lines += [f'#include "{os.path.join(content.root, dep)}"' for dep in includes]
    return "\n".join(lines) + "\n" + entry.get("code", "")


def group_unit(content, group, prelude):
    lines = [f'#include "{prelude}"']
    lines += [f'#include "{os.path.join(content.root, f)}"' for f in content.closure(group)]
    return "\n".join(lines) + "\n"


def compile_one(content, config, f, prelude, workdir):
    """f is a file of content/, or a list of files that must build in one program."""
    if isinstance(f, list):
        name, text = "together__" + "__".join(os.path.basename(g) for g in f), group_unit(content, f, prelude)
        f = " + ".join(f)
    else:
        name, text = f.replace("/", "__"), translation_unit(content, config, f, prelude)
    unit = os.path.join(workdir, name)
    with open(unit, "w") as out:
        out.write(text)
    result = subprocess.run(
        [os.environ.get("CXX", "g++"), *FLAGS, unit], capture_output=True, text=True
    )
    warnings = [line for line in result.stderr.splitlines() if " warning: " in line]
    errors = [line for line in result.stderr.splitlines() if " error: " in line]
    return f, result.returncode == 0, errors, warnings


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("content_dir", nargs="?", default=os.path.join(here, "..", "content"))
    parser.add_argument("--config", default=os.path.join(here, "compile-check.yaml"))
    parser.add_argument("--only", nargs="+", metavar="FILE", help="check only these files, relative to content/")
    parser.add_argument("--warnings", action="store_true", help="print every warning, not only the count")
    parser.add_argument("--jobs", type=int, default=min(4, os.cpu_count() or 1), help="compilers run at once (default 4)")
    args = parser.parse_args()

    content = Content(os.path.abspath(args.content_dir))
    with open(args.config) as f:
        config = yaml.safe_load(f)
    config = {
        "known_failures": config.get("known_failures") or {},
        "instantiations": config.get("instantiations") or {},
        "together": config.get("together") or [],
    }

    problems = config_problems(content, config)
    if problems:
        print("\n".join(problems))
        sys.exit(1)

    template = content.source[TEMPLATE]
    start = template.index("*/") + 2
    targets = args.only or content.files + config["together"]

    with tempfile.TemporaryDirectory() as workdir:
        prelude = os.path.join(workdir, "template-without-main.h")
        with open(prelude, "w") as out:
            out.write(template[start : template.index("int main(")])
        with ThreadPoolExecutor(args.jobs) as pool:
            results = list(pool.map(lambda f: compile_one(content, config, f, prelude, workdir), targets))

    failed = False
    warning_count = 0
    for f, ok, errors, warnings in results:
        known = f in config["known_failures"]
        warning_count += len(warnings)
        if args.warnings:
            for line in warnings:
                print(line.replace(content.root + os.sep, ""))
        if ok and known:
            failed = True
            print(f"FIXED {f}: it compiles now. Remove it from known_failures in compile-check.yaml.")
        elif not ok and not known:
            failed = True
            print(f"FAIL  {f}")
            for line in errors[:10]:
                print("      " + line.replace(content.root + os.sep, ""))

    known_count = sum(1 for f, ok, _, _ in results if not ok and f in config["known_failures"])
    print(
        f"{len(results)} files checked, {known_count} known failures, "
        f"{warning_count} warnings (use --warnings to list them)"
    )
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
