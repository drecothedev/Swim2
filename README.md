# Swim

[Try Swim in your browser](https://drecothedev.github.io/swim-site/)

**Work in progress — an experimental language and compiler research project.**

Swim explores how far we can push an intermediate representation (IR) to improve program performance for specific hardware architectures. The goal is to understand what information an IR should preserve, which transformations help a particular target, and how those choices affect the code that ultimately runs on the hardware.

The longer-term vision is a high-level language that makes CPU and GPU programming more approachable while giving the compiler room to specialize for the target architecture. The language front end is the starting point for that exploration.

## Current state

Swim is still in the early front-end and interpreter stage. The repository contains C++ code for:

- Lexical analysis and tokenization.
- A recursive-descent parser for numeric expressions and statements.
- Expression trees and arithmetic evaluation, including precedence and grouping.
- Print statements, initial variable-declaration scaffolding, and error reporting.

These pieces are incomplete and continue to change. Variable handling and the runtime environment need further work. There is no implemented hardware-specific IR pipeline, optimizing backend, or GPU execution path yet, and the project does not currently demonstrate performance improvements from IR optimization.

### Branches

- `main` is an early snapshot. Its executable currently prints `Hello, World!`; the entry point does not yet connect the lexer, parser, and evaluator.
- [`Development`](https://github.com/drecothedev/Swim2/tree/Development) contains newer integration and expression-visitor work, including an entry point that reads source, tokenizes it, parses statements, and executes them. It is experimental and may be incomplete or broken as the design changes.

There is no stable release, language specification, or compatibility guarantee. Syntax, internal interfaces, build setup, and project structure may change substantially.

## Research direction

The next stages are to:

1. Establish a reliable front end and a small, well-defined language subset with correctness tests.
2. Design an IR that retains useful information for hardware-specific optimization.
3. Explore lowering and optimization passes for selected CPU and GPU architectures.
4. Measure generated programs against clear baselines on the target hardware, checking correctness alongside performance.

Potential experiments include data layout, memory access patterns, vectorization, and parallel execution. These are research directions, not supported features or promised results. The central question is how much performance we can gain through the representation and its transformations, and where the limits are.

## Building the current default branch

The existing Makefile requires `make` and a C++20-capable compiler available as `g++`. From the repository root:

```sh
make -C Swim2
./Swim2/miniLoupe
```

On `main`, the expected output is:

```text
Hello, World!
```

This checks that the current snapshot builds; it does not exercise the language pipeline. `Swim2/source.txt` contains sample language input, but the `main` entry point does not read it yet. The executable name `miniLoupe` and some internal names are left over from earlier development.

To remove the Makefile's build outputs:

```sh
make -C Swim2 clean
```

## Repository layout

- `Swim2/Helpers/LexicalAnalysis/` — lexer and token definitions.
- `Swim2/Parser/` — recursive-descent parser.
- `Swim2/Expression/` — expression representation and evaluation work.
- `Swim2/Statements/` — statement definitions and execution groundwork.
- `Swim2/Error/` — error-reporting support.
- `Swim2/Meta/` — historical notes and handoff summaries; these may describe earlier designs.
- `Swim2.xcodeproj/` — Xcode project files.

Swim is being shared as an ongoing exploration. Feedback on IR design, hardware specialization, correctness, and benchmarking is welcome.
