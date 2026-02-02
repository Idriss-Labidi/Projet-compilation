#include "lexer.h"
#include <cctype>
#include <iostream>

std::unordered_map<std::string, TokenType> Lexer::keywords = {
    {"if", TokenType::IF},
    {"else", TokenType::ELSE},
    {"while", TokenType::WHILE},
    {"for", TokenType::FOR},
    {"return", TokenType::RETURN},
    {"int", TokenType::INT},
    {"void", TokenType::VOID}
};

Lexer::Lexer(const std::string& src)
    : source(src), position(0), line(1), column(1) {}

char Lexer::currentChar() {
    if (position >= source.length()) return '\0';
    return source[position];
}

char Lexer::peekChar() {
    if (position + 1 >= source.length()) return '\0';
    return source[position + 1];
}

void Lexer::advance() {
    if (position < source.length()) {
        if (source[position] == '\n') {
            line++;
            column = 1;
        } else {
            column++;
        }
        position++;
    }
}

void Lexer::skipWhitespace() {
    while (std::isspace(currentChar())) {
        advance();
    }
}

void Lexer::skipComment() {
    if (currentChar() == '/' && peekChar() == '/') {
        while (currentChar() != '\n' && currentChar() != '\0') {
            advance();
        }
    }
}

Token Lexer::readNumber() {
    int startLine = line;
    int startColumn = column;
    std::string value;

    while (std::isdigit(currentChar())) {
        value += currentChar();
        advance();
    }

    return Token(TokenType::NUMBER, value, startLine, startColumn);
}

Token Lexer::readIdentifier() {
    int startLine = line;
    int startColumn = column;
    std::string value;

    while (std::isalnum(currentChar()) || currentChar() == '_') {
        value += currentChar();
        advance();
    }

    // Check if it's a keyword
    auto it = keywords.find(value);
    if (it != keywords.end()) {
        return Token(it->second, value, startLine, startColumn);
    }

    return Token(TokenType::ID, value, startLine, startColumn);
}

Token Lexer::readOperator() {
    int startLine = line;
    int startColumn = column;
    char ch = currentChar();
    
    advance();
    std::string value(1, ch);

    switch (ch) {
        case '+': return Token(TokenType::PLUS, value, startLine, startColumn);
        case '-': return Token(TokenType::MINUS, value, startLine, startColumn);
        case '*': return Token(TokenType::STAR, value, startLine, startColumn);
        case '/': return Token(TokenType::SLASH, value, startLine, startColumn);
        case '%': return Token(TokenType::PERCENT, value, startLine, startColumn);
        
        case '=':
            if (currentChar() == '=') {
                value += currentChar();
                advance();
                return Token(TokenType::EQ, value, startLine, startColumn);
            }
            return Token(TokenType::ASSIGN, value, startLine, startColumn);
        
        case '!':
            if (currentChar() == '=') {
                value += currentChar();
                advance();
                return Token(TokenType::NEQ, value, startLine, startColumn);
            }
            return Token(TokenType::NOT, value, startLine, startColumn);
        
        case '<':
            if (currentChar() == '=') {
                value += currentChar();
                advance();
                return Token(TokenType::LE, value, startLine, startColumn);
            }
            return Token(TokenType::LT, value, startLine, startColumn);
        
        case '>':
            if (currentChar() == '=') {
                value += currentChar();
                advance();
                return Token(TokenType::GE, value, startLine, startColumn);
            }
            return Token(TokenType::GT, value, startLine, startColumn);
        
        case '&':
            if (currentChar() == '&') {
                value += currentChar();
                advance();
                return Token(TokenType::AND, value, startLine, startColumn);
            }
            break;
        
        case '|':
            if (currentChar() == '|') {
                value += currentChar();
                advance();
                return Token(TokenType::OR, value, startLine, startColumn);
            }
            break;
        
        default:
            return Token(TokenType::UNKNOWN, value, startLine, startColumn);
    }

    return Token(TokenType::UNKNOWN, value, startLine, startColumn);
}

Token Lexer::nextToken() {
    skipWhitespace();

    while (currentChar() == '/' && peekChar() == '/') {
        skipComment();
        skipWhitespace();
    }

    int startLine = line;
    int startColumn = column;
    char ch = currentChar();

    if (ch == '\0') {
        return Token(TokenType::END_OF_FILE, "", startLine, startColumn);
    }

    if (std::isdigit(ch)) {
        return readNumber();
    }

    if (std::isalpha(ch) || ch == '_') {
        return readIdentifier();
    }

    switch (ch) {
        case '(': advance(); return Token(TokenType::LPAREN, "(", startLine, startColumn);
        case ')': advance(); return Token(TokenType::RPAREN, ")", startLine, startColumn);
        case '{': advance(); return Token(TokenType::LBRACE, "{", startLine, startColumn);
        case '}': advance(); return Token(TokenType::RBRACE, "}", startLine, startColumn);
        case '[': advance(); return Token(TokenType::LBRACK, "[", startLine, startColumn);
        case ']': advance(); return Token(TokenType::RBRACK, "]", startLine, startColumn);
        case ',': advance(); return Token(TokenType::COMMA, ",", startLine, startColumn);
        case ';': advance(); return Token(TokenType::SEMICOLON, ";", startLine, startColumn);
        
        default:
            return readOperator();
    }
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    Token token = nextToken();

    while (token.type != TokenType::END_OF_FILE) {
        tokens.push_back(token);
        token = nextToken();
    }

    tokens.push_back(token); // Add EOF token
    return tokens;
}
