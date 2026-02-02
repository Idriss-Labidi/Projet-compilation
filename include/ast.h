#ifndef AST_H
#define AST_H

#include <string>
#include <vector>
#include <memory>
#include <iostream>

// Forward declarations
class ASTNode;
class Program;
class Declaration;
class FunctionDecl;
class VariableDecl;
class Statement;
class BlockStatement;
class ExpressionStatement;
class IfStatement;
class WhileStatement;
class ForStatement;
class ReturnStatement;
class Expression;
class BinaryOp;
class UnaryOp;
class FunctionCall;
class Variable;
class NumberLiteral;

using ASTNodePtr = std::shared_ptr<ASTNode>;
using DeclPtr = std::shared_ptr<Declaration>;
using StmtPtr = std::shared_ptr<Statement>;
using ExprPtr = std::shared_ptr<Expression>;

// Base class for all AST nodes
class ASTNode {
public:
    virtual ~ASTNode() = default;
    virtual void print(int indent = 0) const = 0;
};

// Program (root node)
class Program : public ASTNode {
public:
    std::vector<DeclPtr> declarations;
    
    void print(int indent = 0) const override;
};

// Declarations
class Declaration : public ASTNode {
public:
    virtual ~Declaration() = default;
};

class FunctionDecl : public Declaration {
public:
    std::string returnType;
    std::string name;
    std::vector<std::pair<std::string, std::string>> parameters; // type, name pairs
    std::shared_ptr<BlockStatement> body;
    
    void print(int indent = 0) const override;
};

class VariableDecl : public Declaration {
public:
    std::string type;
    std::string name;
    ExprPtr initializer;
    
    VariableDecl() : initializer(nullptr) {}
    void print(int indent = 0) const override;
};

// Statements
class Statement : public ASTNode {
public:
    virtual ~Statement() = default;
};

class BlockStatement : public Statement {
public:
    std::vector<StmtPtr> statements;
    
    void print(int indent = 0) const override;
};

class ExpressionStatement : public Statement {
public:
    ExprPtr expression;
    
    void print(int indent = 0) const override;
};

class IfStatement : public Statement {
public:
    ExprPtr condition;
    StmtPtr thenBranch;
    StmtPtr elseBranch;
    
    IfStatement() : elseBranch(nullptr) {}
    void print(int indent = 0) const override;
};

class WhileStatement : public Statement {
public:
    ExprPtr condition;
    StmtPtr body;
    
    void print(int indent = 0) const override;
};

class ForStatement : public Statement {
public:
    ExprPtr initializer;  // Changed to ExprPtr for initialization expression
    ExprPtr condition;
    ExprPtr update;
    StmtPtr body;
    
    ForStatement() : initializer(nullptr), condition(nullptr), update(nullptr) {}
    void print(int indent = 0) const override;
};

class ReturnStatement : public Statement {
public:
    ExprPtr value;
    
    ReturnStatement() : value(nullptr) {}
    void print(int indent = 0) const override;
};

// Expressions
class Expression : public ASTNode {
public:
    virtual ~Expression() = default;
};

class BinaryOp : public Expression {
public:
    std::string op;
    ExprPtr left;
    ExprPtr right;
    
    void print(int indent = 0) const override;
};

class UnaryOp : public Expression {
public:
    std::string op;
    ExprPtr operand;
    
    void print(int indent = 0) const override;
};

class FunctionCall : public Expression {
public:
    std::string name;
    std::vector<ExprPtr> arguments;
    
    void print(int indent = 0) const override;
};

class Variable : public Expression {
public:
    std::string name;
    
    Variable(const std::string& n) : name(n) {}
    void print(int indent = 0) const override;
};

class NumberLiteral : public Expression {
public:
    int value;
    
    NumberLiteral(int v) : value(v) {}
    void print(int indent = 0) const override;
};

#endif
