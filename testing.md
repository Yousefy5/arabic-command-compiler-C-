# Testing

There are two levels of testing: unit tests for each module, and end to end tests for the whole path from Arabic input to printed output.

## Unit tests

One file per module, in `tests/`:

| File | Module |
|------|--------|
| `test_lexer.cpp` | lexer |
| `test_parser.cpp` | parser |
| `test_symbol_table.cpp` | symbol table |
| `test_semantic.cpp` | semantic analyzer |
| `test_codegen.cpp` | code generator |
| `test_interpreter.cpp` | interpreter |

Each test prints `[ OK ]` or `[FAIL]` for every check and a summary such as `12/12 checks passed.` The helpers are in `tests/test_utils.h`.

### How to run (CMake)

```
cmake -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Every `tests/test_*.cpp` file that is not empty becomes its own test program.

## End to end tests

These run the finished program on a whole file and check the output and the exit code.

### How to run

```
arabic_compiler.exe program.txt
```

Without CMake (Windows, g++):

```
g++ -std=c++17 -I src src\main.cpp src\lexer.cpp src\parser.cpp src\semantic.cpp src\symbol_table.cpp src\codegen.cpp src\interpreter.cpp -o arabic_compiler.exe
```

### Test cases

| # | Input | Expected |
|---|-------|----------|
| 1 | `عرف س` / `س = 5` / `عرف ص` / `ص = 3` / `اجمع س ص` / `اطبع س` / `اطرح س ص` / `اطبع س` / `انتهى` | prints `س = 8` then `س = 5`, exit 0 |
| 2 | `اطبع س` | semantic error: variable not declared, exit 1 |
| 3 | `عرف س` / `عرف س` | semantic error: already declared, exit 1 |
| 4 | `عرف س` / `اطبع س` | semantic error: variable has no value, exit 1 |
| 5 | `كلام س` | lexical error: Unknown Command, exit 1 |
| 6 | `عرف س` / `س = 1` / `عرف ص` / `ص = 2` / `اجمع س, ص` | syntax error: Invalid Add Statement, exit 1 |
| 7 | `عرف س1` | syntax error: Invalid Declare Statement, exit 1 |
| 8 | `س = -5` | syntax error: Invalid Assignment Statement, exit 1 |
| 9 | `اجمع س 3` | syntax error: Invalid Add Statement, exit 1 |
| 10 | `عرف س` / `س = 1` / `انتهى` / `اطبع س` | prints nothing (the program ended first), exit 0 |
| 11 | an empty file | prints nothing, exit 0 |

To see the generated instructions for a program, add `--ir`:

```
arabic_compiler.exe program.txt --ir
```

For test case 1 this prints:

```
DECLARE س
MOV س, 5
DECLARE ص
MOV ص, 3
ADD س, ص
PRINT س
SUB س, ص
PRINT س
HALT
```

## Notes

- Save program files as UTF-8.
- On the Windows console the Arabic letters may show as boxes because of the console font. The text is still correct. To check it, send the output to a file and open it in Notepad:
  ```
  arabic_compiler.exe program.txt > out.txt
  ```
