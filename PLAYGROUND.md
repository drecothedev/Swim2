# Swim playground contract

Includes optional declaration annotations from Development 07550b1. This is a C++ front-end interpreter,
not an IR pipeline, backend or GPU runtime.

## Build and verify

From the repository root, with a C++20 compiler, Make and Node 22+:

```sh
cd Swim2
make clean
make test
./Swim source.txt
# With Emscripten SDK installed (adjust its path if needed):
source "$HOME/emsdk/emsdk_env.sh"
em++ --version
make wasm
make test-wasm
```

Install the SDK using [Emscripten's instructions](https://emscripten.org/docs/getting_started/downloads.html)
if needed. The last target rebuilds the module, checks native exit status,
stdout and stderr and compares the same expected results with one reusable
WASM instance. It also checks oversized input, deep expressions and recovery.
Verified with Emscripten 7.0.5: all 25 native and WASM cases passed,
along with the additional WASM input-limit and recovery checks.

## Browser API

Serve build/swim.mjs and build/swim.wasm together over HTTP, with the latter
served as application/wasm. In a module script beside the build directory:

```js
import createSwim from './build/swim.mjs';
const { runSwim } = await createSwim();
console.log(runSwim('print(2 + 3 * 5)')); // { output: "17\n", error: null }
```

Initialization is asynchronous; runSwim(source: string) is synchronous.
Each call starts fresh. Output includes print newlines. The error field is
null or the CLI diagnostic without its final newline. Most errors include a
one-based line, not a column; missing parentheses after the print keyword
can lack a location. Handle module loading failures separately.
Browser limits: 65,536 UTF-8 bytes and 256 tokens per statement to bound
memory and recursive parsing, evaluation and destruction.

## Native audit

main.cpp reads a supplied path or source.txt. runner.cpp calls
Helpers/LexicalAnalysis/lexer.cpp and Parser/parser.cpp, then executes
Statements/*.h nodes using Expression/*.h double arithmetic. PrintStatement
now writes to a per-call stream rather than cout. The active failure path
uses standard exceptions, not the Error/ objects. Lexing and parsing finish
before execution, so a later syntax error suppresses earlier prints.

- source.txt prints 25, 17 and 5 on separate lines. Use print(expression).
- Integers, decimals such as 2.5, unary minus, parentheses, left-associative
  multiplication/division before addition/subtraction. print((2+3)*5)
  prints 25; print(8/2/2) prints 2. Native print(1/0) printed inf.
- Newlines or semicolons separate statements. Bare arithmetic produces no output.
- var x = 5; print(x) prints 5. Numeric declarations and identifier lookup
  use Testing bb0058a’s environment, shared only within one run. An unknown
  name returns a runtime error; earlier prints remain in output. No AST is emitted.
- Optional annotations: `var x: Double = 2.5; var y = 4; print(x * y)`
  prints 10. After a colon the parser requires an identifier, followed by
  `=` and the initializer. It discards the type name without checking it.
  Values remain numeric; no type checking or inference is performed.
  `var x: = 10` reports “Expected a type name after ':'.” on line 1.
- No // comments or logical !. Missing operands and unknown characters
  are errors. For example, print(5) followed on line two by @ returns
  no output and "Swim error: unrecognized character: @ at line: 2".
