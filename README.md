# Arabic Command Compiler

A small compiler for a simple Arabic command language, written in C++17.
It reads a program written in Arabic commands, checks it, translates it into
intermediate instructions, and executes it.

Course project for CS 321 - System Programming (AAST, 3rd year).

## Features

- Lexical analysis (splits each line into tokens)
- Syntax analysis (recursive descent parser)
- Symbol table (tracks declared variables)
- Semantic analysis (catches undeclared variables, duplicate declarations, ...)
- Intermediate code generation
- Interpreter that executes the instructions and prints the results

## Supported Commands

| Arabic command | Meaning |
|---|---|
| `عرف س` | Declare a variable |
| `س = 10` | Assign a number to a variable |
| `اجمع س ص` | `س = س + ص` |
| `اطرح س ص` | `س = س - ص` |
| `اطبع س` | Print a variable |
| `انتهى` | End the program |

Notes:

- `اجمع` and `اطرح` take exactly two variables, with no comma and no numbers.
  The result is stored in the first variable.
- Write one command per line.

## Requirements

- A C++17 compiler (g++)
- CMake 3.16 or newer

## Build and Test

```
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## How to Run

The program reads a `.txt` file (UTF-8) with one command per line:

```
./build/arabic_compiler.exe program.txt
```

On Windows, from the folder that contains the executable:

```
arabic_compiler.exe program.txt
```

If no file name is given, the program reads from the console.

To also print the generated intermediate instructions, add `--ir` (the order of the arguments does not matter):

```
arabic_compiler.exe program.txt --ir
```

On Linux or with CMake, from the project folder:

```
./build/arabic_compiler.exe program.txt --ir
```

## Usage Examples

`program.txt`:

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

With `--ir`, the generated instructions are printed first, then the output:

```
--- Instructions ---
DECLARE س
MOV س, 5
DECLARE ص
MOV ص, 3
ADD س, ص
PRINT س
SUB س, ص
PRINT س
HALT
--- Output ---
س = 8
س = 5
```

Each Arabic command and the instruction it produces:

| Arabic command | Instruction |
|---|---|
| `عرف س` | `DECLARE س` |
| `س = 5` | `MOV س, 5` |
| `اجمع س ص` | `ADD س, ص` |
| `اطرح س ص` | `SUB س, ص` |
| `اطبع س` | `PRINT س` |
| `انتهى` | `HALT` |

## Project Structure

| Folder | Content |
|---|---|
| `src/` | Compiler source code (lexer, parser, symbol table, semantic, codegen, interpreter) |
| `tests/` | Unit tests for each stage |
| `docs/` | Documentation |

## Team

| Member | Part |
|---|---|
| Yousef | Lexer and parser |
| Oraby | Symbol table |
| Santa | Semantic analysis |
| Menna | Intermediate code generation and README |
| Yousra | Interpreter and integration |