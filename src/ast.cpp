#include "ast.h"
#include <iomanip>

static void printIndent(int indent) {
    for (int i = 0; i < indent; ++i) std::cout << "  ";
}

void Program::print(int indent) const {
    printIndent(indent);
    std::cout << "Program:" << std::endl;
    for (const auto& decl : declarations) {
        decl->print(indent + 1);
    }
}

void FunctionDecl::print(int indent) const {
    printIndent(indent);
    std::cout << "FunctionDecl: " << returnType << " " << name << "(";
    for (size_t i = 0; i < parameters.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << parameters[i].first << " " << parameters[i].second;
    }
    std::cout << ")" << std::endl;
    if (body) body->print(indent + 1);
}

void VariableDecl::print(int indent) const {
    printIndent(indent);
    std::cout << "VariableDecl: " << type << " " << name;
    if (initializer) {
        std::cout << " =" << std::endl;
        initializer->print(indent + 1);
    } else {
        std::cout << std::endl;
    }
}

void BlockStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "BlockStatement:" << std::endl;
    for (const auto& stmt : statements) {
        stmt->print(indent + 1);
    }
}

void ExpressionStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "ExpressionStatement:" << std::endl;
    if (expression) expression->print(indent + 1);
}

void IfStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "IfStatement:" << std::endl;
    printIndent(indent + 1);
    std::cout << "Condition:" << std::endl;
    condition->print(indent + 2);
    printIndent(indent + 1);
    std::cout << "ThenBranch:" << std::endl;
    thenBranch->print(indent + 2);
    if (elseBranch) {
        printIndent(indent + 1);
        std::cout << "ElseBranch:" << std::endl;
        elseBranch->print(indent + 2);
    }
}

void WhileStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "WhileStatement:" << std::endl;
    printIndent(indent + 1);
    std::cout << "Condition:" << std::endl;
    condition->print(indent + 2);
    printIndent(indent + 1);
    std::cout << "Body:" << std::endl;
    body->print(indent + 2);
}

void ForStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "ForStatement:" << std::endl;
    if (initializer) {
        printIndent(indent + 1);
        std::cout << "Initializer:" << std::endl;
        initializer->print(indent + 2);
    }
    if (condition) {
        printIndent(indent + 1);
        std::cout << "Condition:" << std::endl;
        condition->print(indent + 2);
    }
    if (update) {
        printIndent(indent + 1);
        std::cout << "Update:" << std::endl;
        update->print(indent + 2);
    }
    if (body) {
        printIndent(indent + 1);
        std::cout << "Body:" << std::endl;
        body->print(indent + 2);
    }
}

void ReturnStatement::print(int indent) const {
    printIndent(indent);
    std::cout << "ReturnStatement:" << std::endl;
    if (value) value->print(indent + 1);
}

void BinaryOp::print(int indent) const {
    printIndent(indent);
    std::cout << "BinaryOp: " << op << std::endl;
    printIndent(indent + 1);
    std::cout << "Left:" << std::endl;
    left->print(indent + 2);
    printIndent(indent + 1);
    std::cout << "Right:" << std::endl;
    right->print(indent + 2);
}

void UnaryOp::print(int indent) const {
    printIndent(indent);
    std::cout << "UnaryOp: " << op << std::endl;
    operand->print(indent + 1);
}

void FunctionCall::print(int indent) const {
    printIndent(indent);
    std::cout << "FunctionCall: " << name << std::endl;
    for (const auto& arg : arguments) {
        arg->print(indent + 1);
    }
}

void Variable::print(int indent) const {
    printIndent(indent);
    std::cout << "Variable: " << name << std::endl;
}

void NumberLiteral::print(int indent) const {
    printIndent(indent);
    std::cout << "NumberLiteral: " << value << std::endl;
}
