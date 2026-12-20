# Architecture

The Arabic Command Compiler reads a small program written in Arabic commands, checks it, translates it into simple instructions, and runs them. It is built as a pipeline of six stages. Each stage is one module with one owner, and each hands a clean result to the next.

```
 source line      tokens        Stmt         checked Stmt     instructions      output
 ───────────►  Lexer ──► Parser ──► Semantic ──► CodeGen ──► Interpreter ──►  س = 8
                (1)       (2)         (4)           (5)          (6)
                                       ▲                          ▲
                                       └──── Symbol Table (3) ────┘
```

## The stages

| # | Stage | Files | What it does | Input → Output |
|---|-------|-------|--------------|----------------|
| 1 | Lexer | `lexer.h/.cpp` | Cuts one line into tokens (keyword, name, number, `=`, unknown). | line → `vector<Token>` |
| 2 | Parser | `parser.h/.cpp` | Checks the tokens follow the grammar and builds one statement. A recursive descent parser. | tokens → `Stmt` |
| 3 | Symbol Table | `symbol_table.h/.cpp` | Remembers every variable: its value and whether it has one. Built on `std::unordered_map`. | – |
| 4 | Semantic | `semantic.h/.cpp` | Checks the meaning of each statement against the symbol table (declared? has a value?). | `Statement` → list of errors |
| 5 | Code Gen | `codegen.h/.cpp` | Turns each statement into one instruction. | `vector<Stmt>` → `vector<Instruction>` |
| 6 | Interpreter | `interpreter.h/.cpp` | Runs the instructions one by one and prints results. | `vector<Instruction>` → output |

`main.cpp` joins all six stages.

## Data passed between stages

- **Token**: `{ TokenType type; string text; }`
- **Stmt** (parser output): `kind` (`DECLARE, ASSIGN, ADD, SUB, PRINT, HALT`), `target`, `operand`, `operandIsNumber`, `operandNumber`.
- **Statement** (semantic input): same information plus a line number and an `operands` list. `main.cpp` converts `Stmt` into `Statement`.
- **Instruction** (code generator output): `op` (`DECLARE, MOV, ADD, SUB, PRINT, HALT`), `target`, `operand`, `operandIsNumber`, `operandNumber`.

## How `main.cpp` runs the pipeline

1. Read the program from the file given on the command line, or from the console if no file is given. Blank lines are skipped. A UTF-8 byte order mark on the first line is removed.
2. For every line, run the **lexer** and **parser**. A failure is reported with its line number. All lexical and syntax errors are collected before stopping.
3. If there were any, stop with exit code 1.
4. Convert the statements and run the **semantic analyzer** over the whole program. It uses its own symbol table. If it finds any error, print them all and stop with exit code 1.
5. Run the **code generator**. With the `--ir` option the instructions are printed.
6. Run the **interpreter**. It uses a fresh symbol table, because the semantic analyzer already filled its own.

Nothing is executed unless the whole program passed steps 2 to 4.

## Instructions (intermediate code)

| Arabic | Statement | Instruction |
|--------|-----------|-------------|
| `عرف س` | declare | `DECLARE س` |
| `س = 5` | assign | `MOV س, 5` |
| `اجمع س ص` | add | `ADD س, ص` |
| `اطرح س ص` | subtract | `SUB س, ص` |
| `اطبع س` | print | `PRINT س` |
| `انتهى` | end | `HALT` |

## Error handling by stage

Each stage reports its own kind of error. See `error_handling.md`.

## Source layout

```
src/        the six modules and main.cpp
tests/      unit tests, one file per module
docs/       this documentation
CMakeLists.txt
```

Everything is C++17. Source files and input programs are UTF-8.
