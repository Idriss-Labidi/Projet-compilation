# Developer Guide: Extending the Compiler

This guide explains how to add new features to the compiler while maintaining code simplicity and readability.

## Adding a New Token Type

### Example: Add a new operator `**` (power)

#### Step 1: Update `token.h`
```cpp
enum class TokenType {
    // ... existing tokens ...
    POWER,  // Add this
    // ... rest of tokens ...
};
```

#### Step 2: Update `lexer.cpp`
Modify the `readOperator()` method:

```cpp
case '*':
    if (currentChar() == '*') {
        value += currentChar();
        advance();
        return Token(TokenType::POWER, value, startLine, startColumn);
    }
    return Token(TokenType::STAR, value, startLine, startColumn);
```

#### Step 3: Update the Parser
Add a new parsing function for power (highest precedence):

In `parser.h`:
```cpp
ExprPtr parsePower();  // Add after parseUnary
```

In `parser.cpp`:
```cpp
ExprPtr Parser::parseUnary() {
    // ... existing code ...
    return parsePower();  // Change from parseCall
}

ExprPtr Parser::parsePower() {
    auto expr = parseCall();
    
    while (match(TokenType::POWER)) {
        auto binOp = std::make_shared<BinaryOp>();
        binOp->op = "**";
        binOp->left = expr;
        binOp->right = parseUnary();  // Right associative
        expr = binOp;
    }
    
    return expr;
}
```

## Adding a New Statement Type

### Example: Add a `do-while` loop

#### Step 1: Add Token (if needed)
Add `DO` to `TokenType` enum and `Lexer::keywords` in `lexer.cpp`.

#### Step 2: Create AST Node in `ast.h`
```cpp
class DoWhileStatement : public Statement {
public:
    StmtPtr body;
    ExprPtr condition;
    
    void print(int indent = 0) const override;
};
```

#### Step 3: Implement Print Method in `ast.cpp`
```cpp
void DoWhileStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "DoWhileStatement:" << std::endl;
    printIndent(indent + 1);
    std::cout << "Body:" << std::endl;
    body->print(indent + 2);
    printIndent(indent + 1);
    std::cout << "Condition:" << std::endl;
    condition->print(indent + 2);
}
```

#### Step 4: Add Parser Method in `parser.h`
```cpp
StmtPtr parseDoWhileStatement();
```

#### Step 5: Implement Parser in `parser.cpp`
```cpp
// In parseStatement():
if (check(TokenType::DO)) {
    return parseDoWhileStatement();
}

// New method:
StmtPtr Parser::parseDoWhileStatement() {
    consume(TokenType::DO, "Expected 'do'");
    auto body = parseStatement();
    consume(TokenType::WHILE, "Expected 'while'");
    consume(TokenType::LPAREN, "Expected '('");
    auto condition = parseExpression();
    consume(TokenType::RPAREN, "Expected ')'");
    consume(TokenType::SEMICOLON, "Expected ';'");
    
    auto doWhileStmt = std::make_shared<DoWhileStatement>();
    doWhileStmt->body = body;
    doWhileStmt->condition = condition;
    return doWhileStmt;
}
```

## Adding a New Keyword

### Example: Add `break` statement

#### Step 1: Add to `token.h`
```cpp
enum class TokenType {
    // ... existing ...
    BREAK,  // Add this
};
```

#### Step 2: Add to `lexer.cpp`
```cpp
std::unordered_map<std::string, TokenType> Lexer::keywords = {
    // ... existing ...
    {"break", TokenType::BREAK},
};
```

#### Step 3: Create AST Node in `ast.h`
```cpp
class BreakStatement : public Statement {
public:
    void print(int indent = 0) const override;
};
```

#### Step 4: Implement in `ast.cpp`
```cpp
void BreakStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "BreakStatement:" << std::endl;
}
```

#### Step 5: Add to Parser in `parser.h` and `parser.cpp`
```cpp
// In parseStatement():
if (check(TokenType::BREAK)) {
    advance();
    consume(TokenType::SEMICOLON, "Expected ';'");
    return std::make_shared<BreakStatement>();
}
```

## Adding a New Expression Type

### Example: Add ternary operator `? :`

This is more complex as it involves operator precedence.

#### Step 1: Create AST Node in `ast.h`
```cpp
class TernaryOp : public Expression {
public:
    ExprPtr condition;
    ExprPtr trueExpr;
    ExprPtr falseExpr;
    
    void print(int indent = 0) const override;
};
```

#### Step 2: Implement in `ast.cpp`
```cpp
void TernaryOp::print(int indent) const {
    printIndent(indent);
    std::cout << "TernaryOp:" << std::endl;
    printIndent(indent + 1);
    std::cout << "Condition:" << std::endl;
    condition->print(indent + 2);
    printIndent(indent + 1);
    std::cout << "True:" << std::endl;
    trueExpr->print(indent + 2);
    printIndent(indent + 1);
    std::cout << "False:" << std::endl;
    falseExpr->print(indent + 2);
}
```

#### Step 3: Update Parser in `parser.cpp`
```cpp
// Add between parseAssignment and parseLogicalOr
ExprPtr Parser::parseTernary() {
    auto expr = parseLogicalOr();
    
    if (match(TokenType::QUESTION)) {  // Need to add QUESTION token
        auto trueExpr = parseExpression();
        consume(TokenType::COLON, "Expected ':'");  // Need COLON token
        auto falseExpr = parseTernary();  // Right associative
        
        auto ternary = std::make_shared<TernaryOp>();
        ternary->condition = expr;
        ternary->trueExpr = trueExpr;
        ternary->falseExpr = falseExpr;
        return ternary;
    }
    
    return expr;
}

// Update parseAssignment:
ExprPtr Parser::parseAssignment() {
    return parseTernary();  // Change from parseLogicalOr
}
```

## Adding a New Data Type

### Example: Add `double` type

#### Step 1: Update `token.h`
```cpp
enum class TokenType {
    // ... existing ...
    DOUBLE,  // Add this
};
```

#### Step 2: Update `lexer.cpp`
```cpp
std::unordered_map<std::string, TokenType> Lexer::keywords = {
    // ... existing ...
    {"double", TokenType::DOUBLE},
};
```

#### Step 3: Update Parser to Accept Multiple Types
In the parser, wherever you check for `TokenType::INT`, also check for `TokenType::DOUBLE`.

## Best Practices for Extensions

1. **Maintain Separation of Concerns**
   - Lexer: Tokenization only
   - Parser: Syntax analysis only
   - AST: Data structure only

2. **Preserve Operator Precedence**
   - Grammar layer determines precedence
   - Right associativity: call method recursively (e.g., assignment)
   - Left associativity: use while loop (e.g., addition)

3. **Keep Error Messages Meaningful**
   - Include expected token/construct
   - Reference current token when possible

4. **Test Incrementally**
   - Test each component separately
   - Create simple example files
   - Verify AST output is correct

5. **Maintain Code Style**
   - Use clear, descriptive names
   - Follow existing naming conventions
   - Add comments for complex logic

## Common Extension Patterns

### Adding Binary Operator
```cpp
// In parseXxx() method:
while (match(TokenType::OP_TOKEN)) {
    auto binOp = std::make_shared<BinaryOp>();
    binOp->op = "op_symbol";
    binOp->left = expr;
    binOp->right = parseNextLevel();
    expr = binOp;
}
```

### Adding Unary Operator
```cpp
// In parseUnary() method:
if (match(TokenType::OP_TOKEN)) {
    auto unaryOp = std::make_shared<UnaryOp>();
    unaryOp->op = "op_symbol";
    unaryOp->operand = parseUnary();
    return unaryOp;
}
```

### Adding Control Flow Statement
```cpp
// Create new Statement subclass
class MyStatement : public Statement {
    // Add members
    void print(int indent = 0) const override;
};

// Add parser method
StmtPtr Parser::parseMyStatement() {
    // Parse keywords and construct
    auto stmt = std::make_shared<MyStatement>();
    // Populate stmt
    return stmt;
}

// Add to parseStatement()
if (check(TokenType::KEYWORD)) {
    return parseMyStatement();
}
```

## Testing Extensions

After adding a feature, create a test file:

```c
// test_new_feature.c
// Test case for new feature

int main() {
    // Use new feature here
    return 0;
}
```

Run it:
```bash
./compiler test_new_feature.c
```

Verify the AST output is correct.

## Debugging Tips

1. **Print Token Stream**
   - Already done by main.cpp
   - Shows what lexer produces

2. **Print AST**
   - Already done by main.cpp
   - Shows what parser produces

3. **Add Debug Statements**
   ```cpp
   // In parser methods:
   std::cerr << "Parsing XYZ at token: " << currentToken().value << std::endl;
   ```

4. **Check Grammar Rules**
   - Verify parser matches your grammar
   - Ensure precedence is correct

5. **Incremental Testing**
   - Test simple cases first
   - Gradually increase complexity

## Summary

This compiler uses a modular, extensible design. Adding features involves:

1. **Lexer**: Recognize tokens (if needed)
2. **AST**: Define node structures
3. **Parser**: Implement grammar rules
4. **Test**: Verify with examples

The straightforward design makes extensions clear and maintainable.
