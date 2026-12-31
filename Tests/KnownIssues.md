# Swim diagnostic issues and open decisions

Run `make -C Swim2 Swim` from the repository root first. The parser normally
identifies the source line once, consistent with the error reporting goal in
Swim2/Meta/handoffs.md. Both cases below correctly reject the program with
exit 1 and empty stdout. The defects concern diagnostic quality. The precise
replacement wording in the fixtures is proposed.

## QA-01 — Incomplete location in grouping error (low severity)

Run `Swim2/Swim Tests/Negative/Syntax/group_close.swim` with input `(2`.
Expect a single line location and a missing closing parenthesis message.
Actual stderr is `Swim error: Line 1: syntax error: Error. Expected ')'. at line: `
with a trailing space and no number after the second label. Parser::primary
adds an unfinished suffix to the location already supplied by errorAt.

## QA-02 — Missing location after print (low severity)

Run `Swim2/Swim Tests/Negative/Syntax/print_open.swim` with input `print 2`.
Expect a line 1 syntax error explaining that print requires an opening
parenthesis. Actual stderr is `Swim error: Error. Expects a '(' after keyword: print`.
Parser::printStatement throws directly, bypassing errorAt.

## Current contract and open decisions

Required cases cover double arithmetic, grouping, unary minus, initialized
var declarations, lookup, print, discarded expressions, statement separators,
AST rendering and rejection of malformed inputs or unresolved names.
The following probes describe current behavior only. To repeat one, run
`printf '%s\n' 'print(1/0)' | Swim2/Swim /dev/stdin` and substitute the input.

| Input | Observed behavior | Open question |
| --- | --- | --- |
| `var a=1;var a=2;print(a)` | Prints 2, exit 0 | Allow replacement or diagnose redeclaration? |
| `print(1/0)` | Prints inf, exit 0 | Allow nonfinite results or report an error? |
| `print(!2)`, `print(+2)` | Lexer rejects ! and parser rejects unary +, exit 1 | Which prefix operators and operand types should be supported? |
| `let a=1` | Parser rejects let, exit 1 | Immutable bindings are a proposed feature. |
| `var a=1;a=3` | Separator error at the second equals sign, exit 1 | Assignment syntax and mutability rules remain open. |
| `print(1.23456789)`, `print(1/3)` | Prints 1.23457 and 0.333333, exit 0. AST also rounds the literal. | Specify display precision and whether AST literals must round-trip. |

The parser mentions Bang, but the lexer rejects it and the unary evaluator
always negates. Define its semantics before enabling it. No required case
depends on these open choices.
