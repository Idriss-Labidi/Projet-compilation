#include "parser.h"
#include <iostream>

Parser::Parser(const std::vector<Token>& tokens)
    : tokens(tokens), current(0) {}

Token Parser::currentToken() const {
    if (current >= tokens.size()) {
        return tokens.back();
    }
    return tokens[current];
}

Token Parser::peekToken(int offset) const {
    size_t pos = current + offset;
    if (pos >= tokens.size()) {
        return tokens.back();
    }
    return tokens[pos];
}

Token Parser::advance() {
    Token token = currentToken();
    if (current < tokens.size()) {
        current++;
    }
    return token;
}

bool Parser::match(TokenType type) {
    if (check(type)) {
        advance();
        return true;
    }
    return false;
}

bool Parser::check(TokenType type) const {
    return currentToken().type == type;
}

Token Parser::consume(TokenType type, const std::string& message) {
    if (check(type)) {
        return advance();
    }
    throw ParseError(message + " at line " + std::to_string(currentToken().line));
}

std::shared_ptr<Program> Parser::parseProgram() {
    auto program = std::make_shared<Program>();

    while (!check(TokenType::END_OF_FILE)) {
        try {
            auto decl = parseDeclaration();
            if (decl) {
                program->declarations.push_back(decl);
            }
        } catch (const ParseError& e) {
            std::cerr << "Parse error: " << e.what() << std::endl;
            // Synchronize by skipping to next statement
            while (!check(TokenType::END_OF_FILE) && !check(TokenType::SEMICOLON)) {
                advance();
            }
            if (check(TokenType::SEMICOLON)) advance();
        }
    }

    return program;
}

DeclPtr Parser::parseDeclaration() {
    // Check if it's a type keyword
    if (!check(TokenType::INT) && !check(TokenType::VOID)) {
        throw ParseError("Expected type declaration");
    }

    std::string returnType = currentToken().value;
    advance();

    if (!check(TokenType::ID)) {
        throw ParseError("Expected identifier");
    }

    std::string name = currentToken().value;
    advance();

    // Check if it's a function or variable
    if (check(TokenType::LPAREN)) {
        // It's a function - backtrack and reparse
        current -= 2; // Back up to type
        return parseFunctionDeclaration();
    } else if (check(TokenType::ASSIGN) || check(TokenType::SEMICOLON)) {
        // It's a variable - backtrack and reparse
        current -= 2; // Back up to type
        return parseVariableDeclaration();
    }

    throw ParseError("Expected '(' or '=' or ';' in declaration");
}

DeclPtr Parser::parseFunctionDeclaration() {
    auto func = std::make_shared<FunctionDecl>();

    func->returnType = currentToken().value;
    advance(); // skip return type

    func->name = consume(TokenType::ID, "Expected function name").value;
    consume(TokenType::LPAREN, "Expected '('");

    // Parse parameters
    while (!check(TokenType::RPAREN)) {
        std::string paramType = consume(TokenType::INT, "Expected parameter type").value;
        std::string paramName = consume(TokenType::ID, "Expected parameter name").value;
        func->parameters.push_back({paramType, paramName});

        if (!check(TokenType::RPAREN)) {
            consume(TokenType::COMMA, "Expected ',' between parameters");
        }
    }

    consume(TokenType::RPAREN, "Expected ')'");
    func->body = std::dynamic_pointer_cast<BlockStatement>(parseBlockStatement());

    return func;
}

DeclPtr Parser::parseVariableDeclaration() {
    auto var = std::make_shared<VariableDecl>();

    var->type = consume(TokenType::INT, "Expected type").value;
    var->name = consume(TokenType::ID, "Expected variable name").value;

    if (match(TokenType::ASSIGN)) {
        var->initializer = parseExpression();
    }

    consume(TokenType::SEMICOLON, "Expected ';'");
    return var;
}

StmtPtr Parser::parseStatement() {
    if (check(TokenType::LBRACE)) {
        return parseBlockStatement();
    }
    if (check(TokenType::IF)) {
        return parseIfStatement();
    }
    if (check(TokenType::WHILE)) {
        return parseWhileStatement();
    }
    if (check(TokenType::FOR)) {
        return parseForStatement();
    }
    if (check(TokenType::RETURN)) {
        return parseReturnStatement();
    }
    if (check(TokenType::INT)) {
        auto varDecl = parseVariableDeclaration();
        return nullptr; // Skip variable declarations in statements
    }

    return parseExpressionStatement();
}

StmtPtr Parser::parseBlockStatement() {
    auto block = std::make_shared<BlockStatement>();

    consume(TokenType::LBRACE, "Expected '{'");

    while (!check(TokenType::RBRACE) && !check(TokenType::END_OF_FILE)) {
        auto stmt = parseStatement();
        if (stmt) {
            block->statements.push_back(stmt);
        }
    }

    consume(TokenType::RBRACE, "Expected '}'");
    return block;
}

StmtPtr Parser::parseIfStatement() {
    consume(TokenType::IF, "Expected 'if'");
    consume(TokenType::LPAREN, "Expected '('");
    auto condition = parseExpression();
    consume(TokenType::RPAREN, "Expected ')'");

    auto ifStmt = std::make_shared<IfStatement>();
    ifStmt->condition = condition;
    ifStmt->thenBranch = parseStatement();

    if (match(TokenType::ELSE)) {
        ifStmt->elseBranch = parseStatement();
    }

    return ifStmt;
}

StmtPtr Parser::parseWhileStatement() {
    consume(TokenType::WHILE, "Expected 'while'");
    consume(TokenType::LPAREN, "Expected '('");
    auto condition = parseExpression();
    consume(TokenType::RPAREN, "Expected ')'");

    auto whileStmt = std::make_shared<WhileStatement>();
    whileStmt->condition = condition;
    whileStmt->body = parseStatement();

    return whileStmt;
}

StmtPtr Parser::parseForStatement() {
    consume(TokenType::FOR, "Expected 'for'");
    consume(TokenType::LPAREN, "Expected '('");

    auto forStmt = std::make_shared<ForStatement>();

    // Initializer - can be a variable declaration or expression
    if (!check(TokenType::SEMICOLON)) {
        if (check(TokenType::INT)) {
            // Parse variable declaration but extract as expression for now
            advance(); // skip int
            std::string varName = consume(TokenType::ID, "Expected variable name").value;
            
            if (match(TokenType::ASSIGN)) {
                forStmt->initializer = parseExpression();
            }
            consume(TokenType::SEMICOLON, "Expected ';'");
        } else {
            forStmt->initializer = parseExpression();
            consume(TokenType::SEMICOLON, "Expected ';'");
        }
    } else {
        advance(); // skip semicolon
    }

    // Condition
    if (!check(TokenType::SEMICOLON)) {
        forStmt->condition = parseExpression();
    }
    consume(TokenType::SEMICOLON, "Expected ';'");

    // Update
    if (!check(TokenType::RPAREN)) {
        forStmt->update = parseExpression();
    }
    consume(TokenType::RPAREN, "Expected ')'");

    forStmt->body = parseStatement();
    return forStmt;
}

StmtPtr Parser::parseReturnStatement() {
    consume(TokenType::RETURN, "Expected 'return'");

    auto returnStmt = std::make_shared<ReturnStatement>();

    if (!check(TokenType::SEMICOLON)) {
        returnStmt->value = parseExpression();
    }

    consume(TokenType::SEMICOLON, "Expected ';'");
    return returnStmt;
}

StmtPtr Parser::parseExpressionStatement() {
    auto expr = parseExpression();
    consume(TokenType::SEMICOLON, "Expected ';'");

    auto exprStmt = std::make_shared<ExpressionStatement>();
    exprStmt->expression = expr;
    return exprStmt;
}

ExprPtr Parser::parseExpression() {
    return parseAssignment();
}

ExprPtr Parser::parseAssignment() {
    auto expr = parseLogicalOr();

    if (match(TokenType::ASSIGN)) {
        auto right = parseAssignment();
        auto binOp = std::make_shared<BinaryOp>();
        binOp->op = "=";
        binOp->left = expr;
        binOp->right = right;
        return binOp;
    }

    return expr;
}

ExprPtr Parser::parseLogicalOr() {
    auto expr = parseLogicalAnd();

    while (match(TokenType::OR)) {
        auto binOp = std::make_shared<BinaryOp>();
        binOp->op = "||";
        binOp->left = expr;
        binOp->right = parseLogicalAnd();
        expr = binOp;
    }

    return expr;
}

ExprPtr Parser::parseLogicalAnd() {
    auto expr = parseEquality();

    while (match(TokenType::AND)) {
        auto binOp = std::make_shared<BinaryOp>();
        binOp->op = "&&";
        binOp->left = expr;
        binOp->right = parseEquality();
        expr = binOp;
    }

    return expr;
}

ExprPtr Parser::parseEquality() {
    auto expr = parseComparison();

    while (true) {
        if (match(TokenType::EQ)) {
            auto binOp = std::make_shared<BinaryOp>();
            binOp->op = "==";
            binOp->left = expr;
            binOp->right = parseComparison();
            expr = binOp;
        } else if (match(TokenType::NEQ)) {
            auto binOp = std::make_shared<BinaryOp>();
            binOp->op = "!=";
            binOp->left = expr;
            binOp->right = parseComparison();
            expr = binOp;
        } else {
            break;
        }
    }

    return expr;
}

ExprPtr Parser::parseComparison() {
    auto expr = parseAdditive();

    while (true) {
        if (match(TokenType::LT)) {
            auto binOp = std::make_shared<BinaryOp>();
            binOp->op = "<";
            binOp->left = expr;
            binOp->right = parseAdditive();
            expr = binOp;
        } else if (match(TokenType::LE)) {
            auto binOp = std::make_shared<BinaryOp>();
            binOp->op = "<=";
            binOp->left = expr;
            binOp->right = parseAdditive();
            expr = binOp;
        } else if (match(TokenType::GT)) {
            auto binOp = std::make_shared<BinaryOp>();
            binOp->op = ">";
            binOp->left = expr;
            binOp->right = parseAdditive();
            expr = binOp;
        } else if (match(TokenType::GE)) {
            auto binOp = std::make_shared<BinaryOp>();
            binOp->op = ">=";
            binOp->left = expr;
            binOp->right = parseAdditive();
            expr = binOp;
        } else {
            break;
        }
    }

    return expr;
}

ExprPtr Parser::parseAdditive() {
    auto expr = parseMultiplicative();

    while (true) {
        if (match(TokenType::PLUS)) {
            auto binOp = std::make_shared<BinaryOp>();
            binOp->op = "+";
            binOp->left = expr;
            binOp->right = parseMultiplicative();
            expr = binOp;
        } else if (match(TokenType::MINUS)) {
            auto binOp = std::make_shared<BinaryOp>();
            binOp->op = "-";
            binOp->left = expr;
            binOp->right = parseMultiplicative();
            expr = binOp;
        } else {
            break;
        }
    }

    return expr;
}

ExprPtr Parser::parseMultiplicative() {
    auto expr = parseUnary();

    while (true) {
        if (match(TokenType::STAR)) {
            auto binOp = std::make_shared<BinaryOp>();
            binOp->op = "*";
            binOp->left = expr;
            binOp->right = parseUnary();
            expr = binOp;
        } else if (match(TokenType::SLASH)) {
            auto binOp = std::make_shared<BinaryOp>();
            binOp->op = "/";
            binOp->left = expr;
            binOp->right = parseUnary();
            expr = binOp;
        } else if (match(TokenType::PERCENT)) {
            auto binOp = std::make_shared<BinaryOp>();
            binOp->op = "%";
            binOp->left = expr;
            binOp->right = parseUnary();
            expr = binOp;
        } else {
            break;
        }
    }

    return expr;
}

ExprPtr Parser::parseUnary() {
    if (match(TokenType::NOT)) {
        auto unaryOp = std::make_shared<UnaryOp>();
        unaryOp->op = "!";
        unaryOp->operand = parseUnary();
        return unaryOp;
    }

    if (match(TokenType::MINUS)) {
        auto unaryOp = std::make_shared<UnaryOp>();
        unaryOp->op = "-";
        unaryOp->operand = parseUnary();
        return unaryOp;
    }

    return parseCall();
}

ExprPtr Parser::parseCall() {
    auto expr = parsePrimary();

    while (check(TokenType::LPAREN)) {
        advance(); // consume '('
        auto call = std::make_shared<FunctionCall>();
        
        if (auto var = std::dynamic_pointer_cast<Variable>(expr)) {
            call->name = var->name;
        }

        while (!check(TokenType::RPAREN)) {
            call->arguments.push_back(parseExpression());
            if (!check(TokenType::RPAREN)) {
                consume(TokenType::COMMA, "Expected ','");
            }
        }

        consume(TokenType::RPAREN, "Expected ')'");
        expr = call;
    }

    return expr;
}

ExprPtr Parser::parsePrimary() {
    if (check(TokenType::NUMBER)) {
        Token numToken = advance();
        return std::make_shared<NumberLiteral>(std::stoi(numToken.value));
    }

    if (check(TokenType::ID)) {
        Token idToken = advance();
        return std::make_shared<Variable>(idToken.value);
    }

    if (match(TokenType::LPAREN)) {
        auto expr = parseExpression();
        consume(TokenType::RPAREN, "Expected ')'");
        return expr;
    }

    throw ParseError("Expected primary expression at token: " + currentToken().value);
}

std::shared_ptr<Program> Parser::parse() {
    return parseProgram();
}
