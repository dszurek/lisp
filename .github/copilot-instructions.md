# Copilot Instructions for Lisp Interpreter Codebase

## Project Overview

- This is a C-based Lisp interpreter with modular architecture:
  - `main.c`: Entry point, REPL loop, file reading, and user interaction.
  - `lisp.c`/`lisp.h`: Core logic for s-expressions, evaluation, arithmetic, logical operations, and environment management.
  - `parse.c`/`parse.h`: Tokenization and parsing of Lisp input into s-expressions.
  - `print.c`/`print.h`: Pretty-printing of s-expressions and results.

## Build & Run

- Compile with:
  ```sh
  cc -std=c11 -Wall -Wextra -o main main.c lisp.c parse.c print.c
  ```
- Run with:
  ```sh
  ./main [optional input file]
  ```
- REPL is default if no file is provided.

## Key Patterns & Conventions

- **S-expression struct**: Defined in `lisp.h` as `sexpr` (or `Lisp` in older code). All interpreter logic operates on this type.
- **Environment/Binding**: `Env` and `Binding` structs in `lisp.h` implement variable storage and scoping. All variable lookups and assignments use these.
- **Evaluation**: All function arguments are recursively passed to `evaluate()` before calculation, supporting nested expressions.
- **Error Handling**: Functions print errors and return `NULL` on failure. The REPL checks for `NULL` and skips printing if an error occurs.
- **Multi-line Input**: REPL accumulates input until parentheses are balanced before parsing and evaluation.
- **Function Dispatch**: Arithmetic and logical operations are dispatched by string comparison on the operator symbol in `evaluate()`.
- **No external dependencies**: Pure C standard library; no third-party libraries.

## Examples

- Arithmetic: `(add 1 2)` or `(+ 1 2)`
- Variable usage: `(set x 5)` then `x`
- Nested: `(+ 1 (* 2 3))`

## Integration Points

- All major logic is in `lisp.c` and accessed via function declarations in `lisp.h`.
- Parsing and printing are separated into their own modules for clarity and maintainability.

## Tips for AI Agents

- Always check for `NULL` after evaluation to avoid segmentation faults.
- When adding new built-in functions, update both the dispatcher in `evaluate()` and add the function prototype to `lisp.h`.
- Follow the modular pattern: keep parsing, printing, and evaluation logic in their respective files.
- Use the provided build/run commands; do not assume a Makefile or other build system.

---

If any section is unclear or missing, please provide feedback for further refinement.
