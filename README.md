# Simple C++ Compiler

A minimal compiler implementation in C++ with a focus on code readability and simplicity.

## Features

- **Lexical Analyser**: Tokenizes the input source code
- **Syntax Analyser**: Uses a recursive descent parser (simplified SLR-like approach)
- **AST Generation**: Builds an Abstract Syntax Tree for the program
- **Support for Basic C-like Syntax**: Variables, functions, control flow, expressions

## Supported Language Features

### Data Types
- `int` - Integer type
- `void` - Function return type

### Control Flow
- `if` / `else` - Conditional statements
- `while` - While loops
- `for` - For loops
- `return` - Function returns

### Operators
- Arithmetic: `+`, `-`, `*`, `/`, `%`
- Comparison: `<`, `<=`, `>`, `>=`, `==`, `!=`
- Logical: `&&`, `||`, `!`
- Assignment: `=`

### Other Features
- Function declarations with parameters
- Variable declarations
- Function calls
- Comments (`//`)

## Project Structure

```
.
├── include/          # Header files
│   ├── token.h      # Token definitions
│   ├── lexer.h      # Lexical analyser interface
│   ├── ast.h        # AST node definitions
│   └── parser.h     # Parser interface
├── src/             # Implementation files
│   ├── main.cpp     # Compiler entry point
│   ├── lexer.cpp    # Lexical analyser implementation
│   ├── ast.cpp      # AST printing utilities
│   └── parser.cpp   # Parser implementation
├── examples/        # Example source files
└── build/           # Build directory (generated)
```

## Building

### Prerequisites
- CMake (version 3.10+)
- C++ compiler with C++17 support (g++, clang++, or MSVC)

### Build Steps

```bash
cd /home/idris/compiler
mkdir -p build
cd build
cmake ..
make
```

The executable will be created at `build/compiler`.

## Usage

```bash
./compiler <source_file.c>
```

The compiler will:
1. Perform lexical analysis and print tokens
2. Perform syntax analysis and print the AST
3. Report any errors found

## Example Programs

### Hello World (simplified)
```c
int main() {
    return 0;
}
```

### Arithmetic Expression
```c
int calculate() {
    int x = 5;
    int y = 10;
    return x + y;
}
```

### Control Flow
```c
int max(int a, int b) {
    if (a > b) {
        return a;
    } else {
        return b;
    }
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

## Architecture

### Lexical Analysis Phase
The `Lexer` class converts raw source text into a stream of tokens:
- Identifies keywords, identifiers, literals, and operators
- Tracks line and column information for error reporting
- Handles comments and whitespace

### Syntax Analysis Phase
The `Parser` class implements a **recursive descent parser**:
- Uses operator precedence climbing for expressions
- Builds an Abstract Syntax Tree
- Provides error recovery for robustness

### AST Structure
The compiler builds an AST with nodes for:
- Programs and declarations (functions, variables)
- Statements (blocks, conditionals, loops, returns)
- Expressions (binary/unary ops, function calls, literals)

## Code Readability Features

- Clear separation of concerns (lexer, parser, AST)
- Descriptive variable and function names
- Comprehensive error messages with line information
- Extensive comments in key sections
- Simple recursive descent parsing approach
- Minimal use of advanced C++ features
