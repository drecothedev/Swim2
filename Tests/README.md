# Swim CLI tests

These black-box tests build the current C++20 interpreter with Make and run each
source path in a fresh Swim process and temporary working directory. They need
Python 3.8+ and the existing macOS C++ toolchain. No Python packages or Xcode
target changes are needed.

## Running tests

From the repository root, use any of these commands.

```sh
make -C Swim2 test
make -C Swim2 test-integration
make -C Swim2 test-negative
make -C Swim2 test-regression
make -C Swim2 test-clean
python3 Tests/run_tests.py Integration/Arithmetic --timeout 2
python3 Tests/run_tests.py syntax
```

Inside the Swim2 source directory, omit `-C Swim2`. Each run invokes
`make Swim` there. For a clean build run `make -C Swim2 clean` from the root
before testing. The separate test-clean target deletes only latest.txt,
latest.json and compatibility.json. Run targets sequentially because they share the executable and reports.

Discovery recursively sorts .swim paths under the three suites. An optional
case-insensitive selector matches a directory name or path relative to Tests.
An empty selection is an error. The default timeout is five seconds per process.

## Adding cases

Create a UTF-8 .swim program and a sibling .expected JSON object with the
same basename. Derive the result independently and review the AST by hand.

* Integration covers Arithmetic, Precedence, Unary, Variables and Statements.
  For `print(2+3)` use the following expectation.

```json
{"output":"5\n","ast":"PRINT ((+ 2 3))\n"}
```

The runner separates stdout at the first `---AST---` marker followed by a
newline. Successful cases require that marker, exit zero and empty stderr.
Both sections are checked exactly after universal newline conversion, including
final newlines. Use an empty output string for a silent declaration or expression.

* Negative groups failures by Lexical, Syntax and Semantic. Semantic currently
  covers evaluation errors. For `print(x)` without a declaration use

```json
{"exit":1,"stderr":"Swim error: Undefined variable 'x'.\n"}
```

Negative cases require empty stdout, no AST and exact stderr and nonzero exit
code. For a confirmed diagnostic defect only, add an `issue` ID from
[KnownIssues.md](KnownIssues.md) and `known_stderr` with the exact broken
diagnostic. Keep the desired diagnostic in `stderr`. Only the known mismatch
is XFAIL. A match to the desired result is XPASS and requires review and
removal of both extra fields. Any other mismatch fails.

* Regression uses the successful-case format. Add a minimal reproducer with
  the corrected output when fixing a bug. Existing cases check declaration,
  print and nested expression visitors across consecutive statements.

## Reports

Results/latest.txt and Results/latest.json describe the last selected run.
They include UTC start time, Git branch, commit and dirty state (null when
unavailable), build log and status, totals, elapsed seconds including build,
and per-case timings, reasons, expected and actual streams and exit codes.
A negative exit code denotes a signal. Timeouts record partial streams and
a null exit. A failed build skips all cases and fails the run.

Success percentage is passed divided by passed + failed + XPASS. XFAIL and
skipped cases are excluded. An empty denominator gives N/A. Failures, crashes,
timeouts, invalid fixtures and XPASS return nonzero. Inspect the individual
records even when the required pass rate is 100%.

## Extending coverage

Once a stage has a stable interface, add focused fixtures for semantic and
type diagnostics, then normalized IR and optimization checks. Compare LLVM
execution to the interpreter on the same inputs. Define precision tolerances
and device availability rules before CPU/GPU comparisons. Keep unsupported
features outside required tests until their behavior is specified.

See [native and browser compatibility checks](Compatibility/README.md) for the separate Node and live Chrome suite.
