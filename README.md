# Arabic Command Compiler

A small compiler and interpreter for an Arabic-keyword programming language, written in C++17. It lexes, parses, semantically checks, compiles to a tiny instruction set, and executes a program — plus a Tkinter GUI front-end for running programs without a terminal.

## The language

A program is a UTF-8 text file with one statement per line.

| Command | Meaning |
|---------|---------|
| `عرف` | declare a variable |
| `اجمع` | add |
| `اطرح` | subtract |
| `اطبع` | print |
| `انتهى` | end the program |

```
عرف س
س = 5
عرف ص
ص = 3
اجمع س ص
اطبع س
اطرح س ص
اطبع س
انتهى
```

Output:

```
س = 8
س = 5
```

Rules: a variable must be declared before use, cannot be declared twice, and must have a value before it's read. The operands of `اجمع`/`اطرح` must be variables, not numbers. See [docs/language_specification.md](docs/language_specification.md) for the full grammar.

## Building

Requires CMake 3.16+ and a C++17 compiler (MinGW g++ on Windows; the build links `-static` there so the resulting `.exe` has no runtime DLL dependencies).

```bash
cmake -B build
cmake --build build
```

This produces the `compiler_core` static library, the `arabic_compiler` executable, and one test binary per non-empty file in `tests/test_*.cpp`.

Without CMake:

```bash
g++ -std=c++17 -I src src/main.cpp src/lexer.cpp src/parser.cpp src/semantic.cpp src/symbol_table.cpp src/codegen.cpp src/interpreter.cpp -o arabic_compiler.exe
```

## Running

```bash
arabic_compiler.exe program.txt
```

Without a file argument, it reads the program from stdin. Pass `--ir` to also print the generated instructions before the program's output.

## Testing

```bash
ctest --test-dir build --output-on-failure
```

Each test binary prints `[ OK ]` / `[FAIL]` per check and a pass/fail summary. See [docs/testing.md](docs/testing.md) for the full list of unit and end-to-end cases.

## GUI

A Tkinter front-end lives in [gui/](gui/) — a textbox to type/paste a program, a Run button, and panels for the generated IR and the program's output.

```bash
python gui/app.py
```

It shells out to a built `arabic_compiler.exe` (auto-detected in `build/`, `cmake-build-debug/`, etc., or pointed to via the `ARABIC_COMPILER_EXE` environment variable) and parses its `--ir` output. If no built executable is found, it falls back to a `[MOCK MODE]` echo so the UI is still usable before the first build.

## Project layout

```
src/        lexer, parser, symbol table, semantic analyzer, code generator, interpreter, main
tests/      unit tests (one per module) + end-to-end sample programs
gui/        Tkinter GUI and subprocess backend
docs/       language specification, architecture, error handling, testing notes
```

## Architecture

```
source text → Lexer → Tokens → Parser → Stmt (AST)
                                   │
                                   ├─→ Semantic Analyzer (own Statement AST, checks declaration/initialization rules)
                                   │
                                   └─→ Code Generator → Instructions → Interpreter → output
```

The lexer never throws; unknown tokens are classified as `UNKNOWN` and rejected by the parser with a precise error message. The parser and semantic analyzer use separate AST types (`Stmt` vs. `Statement`) and separate `SymbolTable` instances — one for compile-time validation, one for runtime execution — so there's no shared mutable state between passes. See [docs/architecture.md](docs/architecture.md) for details, and [docs/error_handling.md](docs/error_handling.md) for how lexical/syntax/semantic errors are reported.


## Team

| Member | Part |
|---|---|
| Yousef Sayed Ahmed | Lexer and parser |
| Abdallah Mohamed | Symbol table |
| Mohamed Walid | Semantic analysis |
| MennaAllah Hegazy | Intermediate code generation and README |
| Yousra Abdelrady | Interpreter and integration |
