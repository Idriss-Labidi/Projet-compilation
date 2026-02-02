# Quick Reference: Simple C++ Compiler

## Build & Run

```bash
# Build
cd /home/idris/compiler
mkdir -p build && cd build
cmake ..
make

# Run
./compiler <source_file>
```

## Supported Syntax

### Function Declaration
```c
int name(int param1, int param2) {
    // body
    return value;
}
```

### Variable Declaration
```c
int x = 10;
int y;
```

### Control Flow
```c
// If-else
if (condition) {
    // ...
} else {
    // ...
}

// While loop
while (condition) {
    // ...
}

// For loop
for (int i = 0; i < 10; i = i + 1) {
    // ...
}

// Return
return value;
```

### Expressions
```c
// Arithmetic
a + b, a - b, a * b, a / b, a % b

// Comparison
a < b, a <= b, a > b, a >= b, a == b, a != b

// Logical
a && b, a || b, !a

// Assignment
x = value
```

## Operators (by Precedence, highest to lowest)

| Precedence | Operator | Associativity |
|-----------|----------|---------------|
| 1 | `()` `()` | Left |
| 2 | `-` `!` (unary) | Right |
| 3 | `*` `/` `%` | Left |
| 4 | `+` `-` | Left |
| 5 | `<` `<=` `>` `>=` | Left |
| 6 | `==` `!=` | Left |
| 7 | `&&` | Left |
| 8 | `\|\|` | Left |
| 9 | `=` | Right |

## Keywords

| Category | Keywords |
|----------|----------|
| Types | `int`, `void` |
| Control | `if`, `else`, `while`, `for`, `return` |

## Comments

```c
// Single-line comment
```

## Example Programs

### Simple Function
```c
int add(int a, int b) {
    return a + b;
}
```

### Loop
```c
int factorial(int n) {
    int result = 1;
    for (int i = 1; i <= n; i = i + 1) {
        result = result * i;
    }
    return result;
}
```

### Conditional
```c
int max(int a, int b) {
    if (a > b) {
        return a;
    } else {
        return b;
    }
}
```

## Output Interpretation

### Lexical Analysis Output
Shows all tokens extracted from source code:
```
Token(TYPE, "value", line, column)
```

### Syntax Analysis Output (AST)
Shows the program structure:
```
Program:
  FunctionDecl: return_type name(params)
    BlockStatement:
      Statement...
```

## File Organization

```
/home/idris/compiler/
├── include/          # Headers: token.h, lexer.h, parser.h, ast.h
├── src/              # Implementation: main.cpp, lexer.cpp, parser.cpp, ast.cpp
├── examples/         # Sample programs
├── build/            # Compiled executable
└── README.md         # Full documentation
```

## Common Commands

```bash
# Build
cd /home/idris/compiler/build && make

# Test all examples
./compiler ../examples/sample.c
./compiler ../examples/simple_expr.c
./compiler ../examples/loop.c
./compiler ../examples/conditional.c

# Check source files
ls ../include/
ls ../src/

# View documentation
cat ../README.md
cat ../ARCHITECTURE.md
```

## Architecture Overview

```
Source Code
    ↓ [Lexer]
Tokens
    ↓ [Parser]
Abstract Syntax Tree (AST)
    ↓ [Print]
Output
```

## Adding Features

See `EXTENDING.md` for detailed instructions on:
- Adding new tokens/operators
- Adding new statement types
- Adding new expression types
- Adding new data types

## Key Files

| File | Purpose |
|------|---------|
| `token.h` | Token type definitions |
| `lexer.h/cpp` | Tokenization |
| `ast.h/cpp` | Program structure |
| `parser.h/cpp` | Syntax analysis |
| `main.cpp` | Compiler entry point |

## Need Help?

- **Syntax**: See `examples/` directory
- **Architecture**: Read `ARCHITECTURE.md`
- **Extending**: Read `EXTENDING.md`
- **Building**: See `README.md`
- **Implementation Details**: Check comments in source files

## Status

✅ Builds without errors
✅ All examples parse correctly
✅ Full lexical & syntax analysis
✅ Clean, readable code
✅ Well documented
