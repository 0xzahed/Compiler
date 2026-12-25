# Arithmetic compiler

A small compiler front end for arithmetic expressions, made for a compiler design course.

## What it does

- Reads numbers, `+`, `-`, `*`, `/` and parentheses with Flex
- Checks the grammar and operator precedence with Bison
- Builds an abstract syntax tree in C

## Build and run

You need GCC, Flex, Bison and Make.

```bash
cd project
make
./compiler
```

## Files

| File | Purpose |
|---|---|
| `compiler.l` | Scanner rules |
| `compiler.y` | Grammar |
| `ast.c`, `ast.h` | Syntax tree |
| `main.c` | Program entry |
