# Language Specification

A program is a text file (UTF-8). Each line holds **one statement**. Blank lines are ignored. There are five commands and one assignment.

## Commands

| Command | Meaning |
|---------|---------|
| `عرف` | declare a variable |
| `اجمع` | add |
| `اطرح` | subtract |
| `اطبع` | print |
| `انتهى` | end the program |

## Grammar

```
statement  := declare | assign | add | subtract | print | end

declare    := "عرف"   NAME
assign     := NAME "=" ( NUMBER | NAME )
add        := "اجمع"  NAME NAME
subtract   := "اطرح"  NAME NAME
print      := "اطبع"  NAME
end        := "انتهى"
```

## Tokens

- **Keyword:** one of the five commands above.
- **NAME:** a word made of letters. It cannot contain digits, spaces, or punctuation, and it cannot be a keyword.
- **NUMBER:** one or more digits (a whole number, zero or more). Negative numbers and decimals are not supported.
- **`=`:** the assignment sign.
- Any other symbol (for example `,` `-` `#`) is an *unknown* token and makes the line invalid.

Tokens are separated by spaces. The operands of `اجمع` and `اطرح` are separated by a space, not a comma.

## Meaning of each statement

| Statement | Meaning |
|-----------|---------|
| `عرف س` | Creates the variable `س`. It has no value yet. |
| `س = 5` | Gives `س` the value 5. |
| `س = ص` | Copies the value of `ص` into `س`. |
| `اجمع س ص` | `س = س + ص`. The result is stored in the first variable. |
| `اطرح س ص` | `س = س - ص`. The result is stored in the first variable. |
| `اطبع س` | Prints the name and value, for example `س = 8`. |
| `انتهى` | Stops the program. Lines after it are checked but not run. |

## Rules

1. A variable must be declared before it is used.
2. A variable cannot be declared twice.
3. A variable must have a value before it is read (printed, added, subtracted, or copied from).
4. The operands of `اجمع` and `اطرح` must be variables, not numbers.
5. Values are whole numbers.

## Example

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

## Running

```
arabic_compiler.exe program.txt
```

Without a file name the program reads from the console. The option `--ir` also prints the generated instructions before the output.
