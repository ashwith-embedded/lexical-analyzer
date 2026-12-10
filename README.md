# Lexical Analyzer

A C programming project that reads C source code, identifies different tokens, and performs basic lexical validation.

## Overview

The Lexical Analyzer processes a C source file and separates the source code into individual tokens. It identifies keywords, identifiers, constants, operators, special characters, and string and character literals. It also handles comments and checks bracket matching.

## Features

- Identifies C keywords and identifiers.
- Recognises integer and floating-point constants.
- Validates binary, octal, hexadecimal, and decimal constants.
- Identifies operators and special characters.
- Recognises string and character literals.
- Handles single-line and multiline comments.
- Checks matching curly braces, parentheses, and square brackets.
- Reports invalid identifiers and numeric constants.

## Technologies Used

- C Programming
- File Handling
- Pointers and Arrays
- String Handling
- Character Handling
- Static Variables
- Custom Tokenisation

## Compilation

```bash
gcc *.c -o lexical_analyzer
```

## Execution

```bash
./lexical_analyzer
```

The program reads the source code from `sample.c`.

## What I Learned

- Developing a custom tokenisation function.
- Understanding how lexical analysis works.
- Working with pointers and strings.
- Identifying different types of C tokens.
- Validating numeric constants.
- Handling comments and checking bracket matching.
- Reading source code using file handling.
