#ifndef PARSER_H
#define PARSER_H

#include "token.h"
#include "ast.h"
#include <vector>
#include <memory>
#include <stdexcept>

class ParseError : public std::runtime_error {
public:
    ParseError(const std::string& msg) : std::runtime_error(msg) {}
};

class Parser {
private:
    std::vector<Token> tokens;
    size_t current;
    
    Token currentToken() const;
    Token peekToken(int offset = 1) const;
    Token advance();
    bool match(TokenType type);
    bool check(TokenType type) const;
    Token consume(TokenType type, const std::string& message);
    
    // Parsing methods
    std::shared_ptr<Program> parseProgram();
    DeclPtr parseDeclaration();
    DeclPtr parseFunctionDeclaration();
    DeclPtr parseVariableDeclaration();
    
    StmtPtr parseStatement();
    StmtPtr parseBlockStatement();
    StmtPtr parseIfStatement();
    StmtPtr parseWhileStatement();
    StmtPtr parseForStatement();
    StmtPtr parseReturnStatement();
    StmtPtr parseExpressionStatement();
    
    ExprPtr parseExpression();
    ExprPtr parseAssignment();
    ExprPtr parseLogicalOr();
    ExprPtr parseLogicalAnd();
    ExprPtr parseEquality();
    ExprPtr parseComparison();
    ExprPtr parseAdditive();
    ExprPtr parseMultiplicative();
    ExprPtr parseUnary();
    ExprPtr parsePrimary();
    ExprPtr parseCall();

public:
    Parser(const std::vector<Token>& tokens);
    std::shared_ptr<Program> parse();
};

#endif
