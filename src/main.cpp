#include "lexer.h"
#include "parser.h"
#include <iostream>
#include <fstream>
#include <sstream>


std::string readFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filename);
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <source_file>" << std::endl;
        return 1;
    }

    try {
        // Read source file
        std::string source = readFile(argv[1]);
        std::cout << "=== Lexical Analysis ===" << std::endl;

        // Lexical analysis
        Lexer lexer(source);
        std::vector<Token> tokens = lexer.tokenize();

        std::cout << "Tokens:" << std::endl;
        for (const auto& token : tokens) {
            if (token.type != TokenType::END_OF_FILE) {
                token.print();
            }
        }

        std::cout << "\n=== Syntax Analysis ===" << std::endl;

        // Syntax analysis
        Parser parser(tokens);
        auto program = parser.parse();

        std::cout << "AST:" << std::endl;
        program->print(0);

        std::cout << "\n=== Compilation Successful ===" << std::endl;
        return 0;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
