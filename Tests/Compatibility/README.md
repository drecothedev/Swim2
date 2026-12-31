# Variable compatibility report — 2026-12-28

**NO-GO for variable support.** Native Testing bb0058a supports lookup.
SwimSite 5dea17d pins 693cdf3. Its existing public/wasm assets matched
the live files byte for byte. Both reject identifiers during parsing.
This is a known version gap. No new regression was observed in the
previously supported features. The integrated deployment remains unverified.

| Target | Pass | Fail | Expected failure | Unexpected pass |
| --- | ---: | ---: | ---: | ---: |
| Original native suite | 34 | 0 | 2 | 0 |
| Native compatibility | 18 | 0 | 2 | 0 |
| Local site WASM | 12 | 8 | 2 | 0 |
| Live Pages editor in Chrome | 12 | 8 | 2 | 0 |

Counts are independent. G and H count each run separately. Native omits
the two browser-only rejection cases. The same two known diagnostic
defects appear in every row. See [KnownIssues.md](../KnownIssues.md).
QA-01 appends a dangling location to the grouping error. QA-02 bypasses
the parser's location helper. Neither was introduced by this release.

## Reproduce

Use Node 22+, the native Make toolchain, and a sibling SwimSite checkout
with its generated public/wasm files. Run from the Swim2 repository root.

```sh
make -C Swim2 test
node Tests/Compatibility/check.mjs
node Tests/Compatibility/check.mjs --live
```

The last command also starts installed Chrome in a temporary profile,
loads the [deployed editor](https://drecothedev.github.io/swim-site/),
changes the shared code fragment and clicks Run without reloading between
programs. Set CHROME to override the executable, SWIM_SITE to change the
site checkout or SWIM_MODULE to point at a candidate swim.mjs with its
adjacent binary. The report's sitePin describes the checkout only.
The checker does not build or publish WASM. Verify the candidate assets
against the deployed files after the Main Site Agent publishes them.

```sh
shasum -a 256 ../SwimSite/public/wasm/swim.{mjs,wasm}
for ext in mjs wasm; do
  curl -fsSL "https://drecothedev.github.io/swim-site/wasm/swim.$ext" | shasum -a 256
done
```

The latest completed compatibility run writes Tests/Results/compatibility.json.
Each target checks the same expected output and diagnostic independently.
Native checks exit status and splits off the AST. The existing native suite
checks AST content. WASM must return exact program text and a separate error.
The live test reads both panes. Failures and unexpected passes exit nonzero.

## Reproduce the release blocker

Run each program below in the editor. Replace the code between runs. Keep
the same tab for G and H. The automated cases use newlines for A–E.

| Case | Program | Native expectation | Local WASM and Pages |
| --- | --- | --- | --- |
| A | `var x = 10; print(x)` | 10 | Parser rejects x |
| B | `var x = 10; var y = 5; print(x + y)` | 15 | Parser rejects x |
| C | `var x = 10; var y = 5; var result = x * y; print(result)` | 50 | Parser rejects x |
| D | `var x = 3; var y = x + 4; print(y)` | 7 | Parser rejects x |
| E | `var x = 5; print(x + 2 * 3)` | 11 | Parser rejects x |
| F | `print(unknown)` | Undefined variable 'unknown' | Parser expects a number |
| G1 | `var x = 10; print(x)` | 10 | Parser rejects x |
| G2 | `print(x)` | Undefined variable 'x' | Parser expects a number |
| H1 | `print(2` | Missing closing parenthesis | Matches |
| H2 | `print(6 * 7)` | 42 | Matches |

For A, enter the declaration and print on separate lines to see
`Swim error: Line 2: syntax error: Error. Expected a number, instead found: x`.
F and G2 returned errors without crashing but failed the undefined-name
contract. G1 failed, so browser environment isolation is still unproven.

All five editor examples passed, including precedence, grouping, negative
decimals and a lexical error suppressing earlier output. Both browser
targets accepted 65,536 ASCII bytes and 256 tokens per statement, reset
the token count at a semicolon, rejected one extra byte or token and
then printed 2. No AST leaked into output on successful runs. Recheck
variable output and isolation after integration before clearing the gate.
