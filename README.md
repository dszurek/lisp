# C Lisp Interpreter

A lightweight, feature-rich Lisp interpreter written in C. This project was developed for a computer science course at the **University of Alabama**.

## Author
**Daniel Szurek**

## Overview
This project implements a functional Lisp interpreter capable of parsing and evaluating S-expressions. It supports core Lisp features including dynamic typing, first-class functions (closures), recursion, and lexical scoping. It is designed to be a clean and understandable implementation of the fundamentals of language interpretation.

## Features
*   **Data Types**: Support for Integers (Long), Floating-point numbers (Double), Strings, Symbols, and Lists (Cons cells).
*   **Arithmetic**: Full support for basic arithmetic operations (`add`, `sub`, `mul`, `div`, `mod`) with mixed-type arithmetic (integer/double).
*   **Logic & Control Flow**:
    *   Boolean logic (`and`, `or`, `not`).
    *   Comparisons (`lt`, `lte`, `eq`, `neq`, `gte`).
    *   Conditionals (`if`, `cond`).
*   **Functions**:
    *   `define` for global variable and function definitions.
    *   `lambda` for creating anonymous functions and closures.
    *   Lexical scoping for variable resolution.
*   **List Processing**: Standard list manipulation functions (`cons`, `car`, `cdr`, `list`, `append` via library).
*   **REPL**: Interactive Read-Eval-Print Loop for testing and experimentation.
*   **File Execution**: Ability to interpret Lisp source files.

## Getting Started

### Prerequisites
*   A C compiler (GCC or Clang) supporting C11 standard.
*   Make (optional, but recommended if a Makefile exists, otherwise manual compilation is simple).

### Compilation
To compile the interpreter, run the following command in the project root:

```bash
cc -std=c11 -Wall -Wextra -o main main.c lisp.c parse.c print.c
```

### Running the Interpreter

**Interactive Mode (REPL):**
Run the executable without arguments to start the REPL:
```bash
./main
```

**File Mode:**
Pass a Lisp source file as an argument to execute it:
```bash
./main test.lisp
```

## Language Reference & Examples

### Basic Syntax
The interpreter uses standard S-expression syntax.

```lisp
; This is a comment
(add 1 2)           ; -> 3
(cons 1 (cons 2 ())) ; -> (1 2)
```

### Variables and Functions

**Defining Variables:**
```lisp
(define x 10)
(add x 5) ; -> 15
```

**Defining Functions:**
```lisp
(define square (lambda (x) (mul x x)))
(square 5) ; -> 25
```

**Syntactic Sugar for Definitions:**
```lisp
(define (square x) (mul x x))
```

### Control Flow

**If Statement:**
```lisp
(if (eq 1 1)
    "True branch"
    "False branch")
```

**Cond Statement:**
```lisp
(cond (lt x 0) "Negative"
      (eq x 0) "Zero"
      't       "Positive")
```

### Recursion
The interpreter supports recursive function calls.

**Factorial Example:**
```lisp
(define fact (n)
  (cond (lte n 1) 1
        't (mul n (fact (sub n 1)))))

(fact 5) ; -> 120
```

### Higher-Order Functions
Functions are first-class citizens and can be passed as arguments.

**Map Implementation:**
```lisp
(define map (f L)
  (cond (nil? L) ()
        't (cons (f (car L)) (map f (cdr L)))))

(map (lambda (x) (mul x 2)) '(1 2 3)) ; -> (2 4 6)
```

## Project Structure

*   **`main.c`**: Entry point. Handles the REPL loop and file input reading.
*   **`lisp.c` / `lisp.h`**: Core interpreter logic. Defines `sexpr` structure, environments, evaluation rules (`evaluate`), and built-in primitives.
*   **`parse.c` / `parse.h`**: Tokenizer and parser. Converts raw string input into S-expression trees.
*   **`print.c` / `print.h`**: Pretty-printing logic for displaying S-expressions.
*   **`test.lisp`**: A comprehensive test suite demonstrating various language features.

## License
This project is for educational purposes.
