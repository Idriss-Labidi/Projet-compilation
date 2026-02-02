# Simple C++ Compiler - Architecture Guide

## Overview

This is a simple yet complete C++ compiler implementation that demonstrates the fundamental concepts of compilation. The compiler consists of two main phases:

1. **Lexical Analysis** - Converts source code into tokens
2. **Syntax Analysis** - Parses tokens into an Abstract Syntax Tree (AST)

## Architecture Components

### 1. Lexical Analyzer (`lexer.h`, `lexer.cpp`)

The lexer tokenizes the input source code.

**Key Responsibilities:**
- Identify keywords (`if`, `else`, `while`, `for`, `return`, `int`, `void`)
- Recognize identifiers and numeric literals
- Detect operators and punctuation
- Skip whitespace and comments
- Track line and column information for error reporting

**Main Methods:**
- `nextToken()` - Returns the next token from the source
- `tokenize()` - Tokenizes the entire source and returns a vector of tokens

**Token Types** (enum class `TokenType`):
- Keywords: `IF`, `ELSE`, `WHILE`, `FOR`, `RETURN`, `INT`, `VOID`
- Literals: `ID` (identifier), `NUMBER`
- Operators: `PLUS`, `MINUS`, `STAR`, `SLASH`, `PERCENT`, `ASSIGN`, `EQ`, `NEQ`, `LT`, `LE`, `GT`, `GE`, `AND`, `OR`, `NOT`
- Punctuation: `LPAREN`, `RPAREN`, `LBRACE`, `RBRACE`, `SEMICOLON`, `COMMA`
- Special: `END_OF_FILE`

### 2. Abstract Syntax Tree (`ast.h`, `ast.cpp`)

The AST represents the program structure in a hierarchical format.

**Node Hierarchy:**

```
ASTNode (base)
├── Program
├── Declaration
│   ├── FunctionDecl
│   └── VariableDecl
├── Statement
│   ├── BlockStatement
│   ├── ExpressionStatement
│   ├── IfStatement
│   ├── WhileStatement
│   ├── ForStatement
│   └── ReturnStatement
└── Expression
    ├── BinaryOp
    ├── UnaryOp
    ├── FunctionCall
    ├── Variable
    └── NumberLiteral
```

**Key Features:**
- Each node has a `print()` method for debugging
- Uses `std::shared_ptr` for safe memory management
- Type aliases for clarity: `ASTNodePtr`, `DeclPtr`, `StmtPtr`, `ExprPtr`

### 3. Recursive Descent Parser (`parser.h`, `parser.cpp`)

The parser uses **recursive descent** to parse tokens into an AST. This approach uses mutual recursion to match the grammar structure.

**Grammar Rules** (simplified):

```
Program          → Declaration*
Declaration      → FunctionDecl | VariableDecl
FunctionDecl     → Type ID '(' Parameters? ')' BlockStatement
VariableDecl     → Type ID ('=' Expression)? ';'
Parameters       → Type ID (',' Type ID)*

Statement        → BlockStatement | IfStatement | WhileStatement 
                 | ForStatement | ReturnStatement | ExpressionStatement
BlockStatement   → '{' Statement* '}'
IfStatement      → 'if' '(' Expression ')' Statement ('else' Statement)?
WhileStatement   → 'while' '(' Expression ')' Statement
ForStatement     → 'for' '(' Expression? ';' Expression? ';' Expression? ')' Statement
ReturnStatement  → 'return' Expression? ';'
ExpressionStatement → Expression ';'

Expression       → Assignment
Assignment       → LogicalOr ('=' Assignment)?
LogicalOr        → LogicalAnd ('||' LogicalAnd)*
LogicalAnd       → Equality ('&&' Equality)*
Equality         → Comparison (('==' | '!=') Comparison)*
Comparison       → Additive (('<' | '<=' | '>' | '>=') Additive)*
Additive         → Multiplicative (('+' | '-') Multiplicative)*
Multiplicative   → Unary (('*' | '/' | '%') Unary)*
Unary            → ('!' | '-') Unary | Call
Call             → Primary ('(' Arguments? ')')*
Primary          → NUMBER | ID | '(' Expression ')'
```

**Parsing Strategy:**
- **Operator Precedence:** Achieved through grammar layering (recursive functions)
- **Error Recovery:** Throws `ParseError` with line information when syntax violations occur
- **Token Lookahead:** Can look ahead to distinguish between function and variable declarations

### 4. Main Compiler (`main.cpp`)

The entry point that orchestrates the compilation process:

1. Reads source file
2. Creates lexer and tokenizes source
3. Prints tokens (lexical analysis output)
4. Creates parser and builds AST
5. Prints AST (syntax analysis output)
6. Reports success or error

## Data Flow

```
Source Code
    ↓
[Lexer] → Tokens
    ↓
[Parser] → Abstract Syntax Tree (AST)
    ↓
Output
```

## Example: Parsing `int add(int a, int b) { return a + b; }`

### Lexical Analysis Output:
```
Token(INT, "int", 1, 1)
Token(ID, "add", 1, 5)
Token(LPAREN, "(", 1, 8)
Token(INT, "int", 1, 9)
Token(ID, "a", 1, 13)
Token(COMMA, ",", 1, 14)
Token(INT, "int", 1, 16)
Token(ID, "b", 1, 20)
Token(RPAREN, ")", 1, 21)
Token(LBRACE, "{", 1, 23)
Token(RETURN, "return", 2, 5)
Token(ID, "a", 2, 12)
Token(PLUS, "+", 2, 14)
Token(ID, "b", 2, 16)
Token(SEMICOLON, ";", 2, 17)
Token(RBRACE, "}", 3, 1)
```

### AST Output:
```
Program:
  FunctionDecl: int add(int a, int b)
    BlockStatement:
      ReturnStatement:
        BinaryOp: +
          Left:
            Variable: a
          Right:
            Variable: b
```

## Key Design Principles

1. **Simplicity**: Code is straightforward and easy to follow
2. **Readability**: Clear variable names and function purposes
3. **Separation of Concerns**: Each class has a single responsibility
4. **Error Information**: Errors include line and column information
5. **Memory Safety**: Uses smart pointers (`std::shared_ptr`) to prevent memory leaks
6. **Extensibility**: Easy to add new operators, keywords, or syntax elements

## Adding New Features

### To Add a New Keyword:
1. Add to `TokenType` enum in `token.h`
2. Add to `Lexer::keywords` map in `lexer.cpp`

### To Add a New Operator:
1. Add to `TokenType` enum in `token.h`
2. Handle in `Lexer::readOperator()` in `lexer.cpp`
3. Add precedence parsing function in parser if needed

### To Add a New Statement Type:
1. Create new `Statement` subclass in `ast.h`
2. Add parsing function in `Parser` class in `parser.h`
3. Implement parsing logic in `parser.cpp`
4. Add print method in `ast.cpp`

## Testing

Example programs are provided in the `examples/` directory:
- `sample.c` - Comprehensive example with functions, loops, and conditionals
- `simple_expr.c` - Basic expressions and variables
- `loop.c` - For loop example
- `conditional.c` - If/else statements

Run tests:
```bash
./compiler examples/sample.c
./compiler examples/loop.c
```

## Limitations

This is a simplified compiler that focuses on code structure. It does not:
- Generate executable code
- Perform semantic analysis or type checking
- Generate LLVM IR or machine code
- Support advanced features (arrays, pointers, structs, etc.)

These limitations are intentional to keep the code simple and readable.
