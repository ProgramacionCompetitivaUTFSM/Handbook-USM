# Handbook USM

Algorithms and data structures for competitive programming, maintained by
students of Universidad Técnica Federico Santa María (UTFSM).

The repository builds two PDFs:

| File          | Source        | Layout                                        |
| ------------- | ------------- | --------------------------------------------- |
| `main.pdf`    | `main.typ`    | Full handbook, A4 portrait, two columns.      |
| `main-wf.pdf` | `main-wf.typ` | Team notebook for contests, A4 landscape, four columns, with an index. |

## Download

Every push to `master` publishes both PDFs as a
[GitHub release](https://github.com/ProgramacionCompetitivaUTFSM/Handbook-USM/releases/latest).

## Build locally

Install [Typst](https://typst.app/) 0.14.2, the version CI uses. Then run:

```bash
typst compile main.typ      # main.pdf
typst compile main-wf.typ   # main-wf.pdf
```

## Repository layout

```
content/      One file per algorithm, grouped as <category>/<subcategory>/<file>
lib/          Typst rendering code (render.typ) and the MD5 plugin for code hashes
scripts/      check-tracker.py, check-compile.py, run-stress-tests.py and the
              page-count optimizer (annealing.py)
stress-tests/ Tests that compare code from content/ against a brute force
tracker.yaml      Order and contents of main.pdf
tracker-wf.yaml   Order and contents of main-wf.pdf, a subset of content/
```

Only files listed in a tracker appear in its PDF. The tracker order is the
order of the PDF.

## Add an algorithm

1. Create the file in the right folder under `content/`. Use `.cpp`, `.py`
   or `.typ`.
2. Start a `.cpp` file with a block comment. The renderer removes the first
   and last line of the comment and renders the rest as Typst markup above
   the code:

   ```cpp
   /*
    *Description:* Range minimum queries in $O(1)$ after $O(n log n)$ build.
    *Status:* Stress-tested, tested on CSES
   */
   ```

   Write the `*Status:*` line in one of these forms:

   - `Stress-tested` if the file has a test in `stress-tests/`.
   - `Stress-tested, tested on <judge>` if a judge also accepted it.
   - `Not tested` otherwise.

   If the code comes from another notebook, add a `*Source:*` line with the
   file and its license:

   ```cpp
    *Source:* KACTL `strings/AhoCorasick.h` (CC0)
   ```

   A `.py` file uses a `"""` docstring in the same way.
3. If the code uses another file of the handbook, name it in a `*Requires:*`
   line of the comment. Write the path relative to `content/`, in backticks:

   ```cpp
    *Requires:* `data-structures/range-queries/sparse-table.cpp`
   ```

   If the file defines the same name as another file that does the same
   job, name that file in an `*Alternative to:*` line, so that nobody copies
   both:

   ```cpp
    *Alternative to:* `maths/modular/binary-pow.cpp` (both define `binpow`)
   ```

4. Add the file name to `tracker.yaml` under its category and subcategory.
5. If the file belongs in the contest notebook, also add it to
   `tracker-wf.yaml`.
6. Run the tracker check:

   ```bash
   python scripts/check-tracker.py tracker.yaml content
   python scripts/check-tracker.py tracker-wf.yaml content --subset
   ```

7. Run the compile check and the stress tests. See
   [Verify the code](#verify-the-code).

## Verify the code

Both checks need `g++` and Python 3. The compile check also needs PyYAML.

### Compile check

```bash
python scripts/check-compile.py
```

The script compiles every `.cpp` file in `content/` with
`g++ -std=c++17 -Wall -Wextra`. Before each file it includes the template
without its `main`, and then the files that its `*Requires:*` line names.
An error fails the check. Warnings are only counted. Use `--warnings` to
list them, and `--only <file>` to check one file.

`scripts/compile-check.yaml` configures the check:

- `instantiations` holds code that uses each template. `g++` does not check
  the body of a template that nothing uses, so every file with a template
  needs an entry. For example:

  ```yaml
  graphs/flow-matching/dinic.cpp:
    code: |
      template struct Dinic<ll>;
  ```

- `together` lists groups of files that one program can need at the same
  time. Each group is compiled as one program, so two files that define the
  same name fail the check.

- `known_failures` lists the files that do not compile yet, each with the
  reason. The check fails if a listed file compiles, so the list can only
  shrink. It is empty. Do not add a file to it. Fix the file instead.

### Stress tests

```bash
python scripts/run-stress-tests.py              # all tests
python scripts/run-stress-tests.py segment-tree # tests whose path contains the text
```

Each file in `stress-tests/` is a program that compares code from `content/`
against a brute force on random inputs. The runner builds each test with
`-fsanitize=address,undefined` and `-D_GLIBCXX_DEBUG`, so an out-of-bounds
access or a signed overflow also fails the test. A test fails when it exits
with a nonzero code, runs for more than 120 seconds or uses more than 2 GB
of memory. The runner handles two tests at a time. Use `--jobs` to change
that.

To add a test:

1. Create `stress-tests/<category>/<subcategory>/<file>.cpp`, with the same
   path as the file it tests. Tests live outside `content/` because
   `check-tracker` requires every file in `content/` to be in `tracker.yaml`.
2. Include the files under test with their path relative to `content/`,
   dependencies first. Then include `stress.h`. The runner includes the
   template without its `main` before the test.
3. Take random numbers from `stress::rnd(lo, hi)`. Its seed is fixed, so a
   failure reproduces on every run.
4. Compare with `CHECK(condition)`. It prints the file and line, and stops
   the test.

```cpp
#include "data-structures/range-queries/fenwick-tree.cpp"
#include "stress.h"

int main() {
  vector<ll> a(10);
  for (ll &x : a) x = stress::rnd(-5, 5);
  fenwick_tree ft(a);
  CHECK(ft.sum(0, 9) == accumulate(a.begin(), a.end(), 0LL));
}
```

## Naming rules

- Use lowercase words separated by hyphens: `segment-tree-lazy.cpp`.
- The file name becomes the section title. `fenwick-tree-2d.cpp` renders as
  "Fenwick Tree 2D".
- Acronyms render in uppercase only if they are in the `title-words` table
  in `lib/render.typ`. Add a new acronym there.
- Prefer a descriptive name over an abbreviation that is not in that table.
- Put one algorithm or data structure in each file.

## Code style

- Indent with two spaces. Do not use tabs.
- Do not use contest macros such as `rep` or `repx`.
- Assume the template in `content/general/templates/template.cpp`.

## Continuous integration

Every pull request runs `.github/workflows/ci.yml`:

- `check-tracker` fails if a tracker lists a file that does not exist, lists
  a file twice, or if `tracker.yaml` misses a file in `content/`.
- `check-compile` runs `scripts/check-compile.py`. It has a limit of 10
  minutes.
- `stress-tests` runs `scripts/run-stress-tests.py`. It has a limit of 15
  minutes.
- `compile` builds both PDFs and attaches them to the run as artifacts, so
  you can review the output of a pull request without building it.

Pushes to `master` also run `release-new-version.yml`, which tags the commit
as `YYYY.MM.DD-<sha>` and publishes both PDFs.

## Team

**Maintainers:** Gabriel Carmona (MrYhatoh), Carlos Lagos (CharlesLakes),
Sebastián Torrealba (storrealbac), Abner Vidal (abner_vidal).

**Contributors:** Javier Oliva (JOliva), Marcelo Lemus (MarceloL), Bastián
Jiménez (FreddyTurbins), Christian Mauch (TooMuchGames).

## License

MIT. See [LICENSE](LICENSE).
