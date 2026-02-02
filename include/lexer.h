#ifndef LEXER_H
#define LEXER_H

#include "token.h"
#include <string>
#include <vector>
#include <unordered_map>

class Lexer {
private:
    std::string source;
    size_t position;
    int line;
    int column;
    
    static std::unordered_map<std::string, TokenType> keywords;

    char currentChar();
    char peekChar();
    void advance();
    void skipWhitespace();
    void skipComment();
    
    Token readNumber();
    Token readIdentifier();
    Token readOperator();

public:
    Lexer(const std::string& src);
    Token nextToken();
    std::vector<Token> tokenize();
};

#endif
