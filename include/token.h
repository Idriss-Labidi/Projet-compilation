#ifndef TOKEN_H
#define TOKEN_H

#include <string>
#include <iostream>

enum class TokenType {
    // Keywords
    IF, ELSE, WHILE, FOR, RETURN, INT, VOID,
    // Identifiers and literals
    ID, NUMBER,
    // Operators
    PLUS, MINUS, STAR, SLASH, PERCENT,
    ASSIGN, EQ, NEQ, LT, LE, GT, GE,
    AND, OR, NOT,
    // Punctuation
    LPAREN, RPAREN, LBRACE, RBRACE, LBRACK, RBRACK,
    COMMA, SEMICOLON,
    // Special
    END_OF_FILE,
    UNKNOWN
};

struct Token {
    TokenType type;
    std::string value;
    int line;
    int column;

    Token() : type(TokenType::UNKNOWN), value(""), line(0), column(0) {}
    
    Token(TokenType t, const std::string& v, int l, int c)
        : type(t), value(v), line(l), column(c) {}

    void print() const {
        std::cout << "Token(" << static_cast<int>(type) << ", \"" << value 
                  << "\", " << line << ", " << column << ")" << std::endl;
    }
};

#endif
