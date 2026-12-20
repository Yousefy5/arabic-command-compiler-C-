# Error Handling

Errors are grouped by the stage that finds them. The program stops with **exit code 1** at the first stage that reports an error, and nothing is executed.

| Stage | Kind | Reported by |
|-------|------|-------------|
| Lexer / Parser | Lexical and syntax errors | `parseLine` |
| Semantic | Semantic errors | `SemanticAnalyzer` |
| Interpreter | Execution errors | `Interpreter` |

Errors are printed to the error stream (`stderr`).

## 1. Lexical errors

A word or symbol that is not part of the language.

| Message | Cause | Example |
|---------|-------|---------|
| `Line N: Lexical Error: Unknown Command` | The line does not start with a command or a variable name, or has no valid shape. | `كلام س` |

## 2. Syntax errors

The line starts with a known command but its shape is wrong.

| Message | Correct form |
|---------|--------------|
| `Syntax Error: Invalid Declare Statement` | `عرف NAME` |
| `Syntax Error: Invalid Assignment Statement` | `NAME = NUMBER` or `NAME = NAME` |
| `Syntax Error: Invalid Add Statement` | `اجمع NAME NAME` |
| `Syntax Error: Invalid Subtract Statement` | `اطرح NAME NAME` |
| `Syntax Error: Invalid Print Statement` | `اطبع NAME` |
| `Syntax Error: Invalid Halt Statement` | `انتهى` alone on the line |

Each is printed as `Line N: <message>`. Examples that cause one: `عرف س1` (a digit in the name), `س = -5` (negative number), `اجمع س 3` (a number operand), `اجمع س, ص` (a comma).

All lexical and syntax errors in the file are reported together.

## 3. Semantic errors

The line is well formed but does not make sense. Messages are in Arabic and include the line number.

| Error | Message | Example |
|-------|---------|---------|
| Undeclared variable | `خطأ دلالي (سطر N): المتغير 'س' لم يتم تعريفه` | `اطبع س` with no `عرف س` before it |
| Duplicate declaration | `خطأ دلالي (سطر N): المتغير 'س' معرّف من قبل` | `عرف س` twice |
| Uninitialized variable | `خطأ دلالي (سطر N): المتغير 'س' ليس له قيمة بعد` | `عرف س` then `اطبع س` |

The same checks apply to the second variable in an assignment, an addition, or a subtraction. The analyzer also defines errors for an invalid assignment, arithmetic, and print (`InvalidAssignment`, `InvalidArithmetic`, `InvalidPrint`). All semantic errors in the program are reported together.

## 4. Execution errors

The interpreter checks again while running and fails safely instead of crashing. It prints `Execution error: <message>` and stops with exit code 1.

| Message | Cause |
|---------|-------|
| `variable not declared: NAME` | The variable does not exist. |
| `variable already declared: NAME` | A second `DECLARE`. |
| `variable has no value: NAME` | The variable is read before it was given a value. |
| `unknown instruction` | An instruction the interpreter does not know. |

When the semantic stage passes, these should not happen. They protect the interpreter if it is used on its own.

## Other errors

- `Error: cannot open file: NAME` — the file given on the command line cannot be opened.

## Known limitation

A number too big for a whole number (for example 99999999999999) is reported as `Line N: stoi` instead of a clear message. The parser converts the number and does not catch that case.
