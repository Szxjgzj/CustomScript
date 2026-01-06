#include <iostream>
#include "RogueScript/Compiler/Lexer.h"
#include "RogueScript/Compiler/Parser.h"
#include "RogueScript/Compiler/AST.h"
#include "RogueScript/Runtime/Interpreter.h"

using namespace RogueScript;

// Token 类型转字符串
const char* tokenTypeName(TokenType type) {
    switch (type) {
        case TokenType::Var: return "Var";
        case TokenType::Identifier: return "Identifier";
        case TokenType::Equal: return "Equal";
        case TokenType::Number: return "Number";
        case TokenType::Semicolon: return "Semicolon";
        case TokenType::Plus: return "Plus";
        case TokenType::Star: return "Star";
        case TokenType::Eof: return "Eof";
        default: return "Other";
    }
}

// 打印 Token 列表
void printTokens(const std::vector<Token>& tokens) {
    std::cout << "\n=== Tokens ===" << std::endl;
    for (size_t i = 0; i < tokens.size(); i++) {
        std::cout << "[" << i << "] "
                  << tokenTypeName(tokens[i].type)
                  << " : \"" << tokens[i].lexeme << "\"" << std::endl;
    }
}

// 打印表达式 AST
void printExpr(Expr* expr, int indent = 0) {
    std::string pad(indent * 2, ' ');
    if (!expr) {
        std::cout << pad << "null" << std::endl;
        return;
    }
    if (auto* lit = dynamic_cast<LiteralExpr*>(expr)) {
        std::cout << pad << "Literal(" << lit->value.lexeme << ")" << std::endl;
    } else if (auto* id = dynamic_cast<IdentifierExpr*>(expr)) {
        std::cout << pad << "Identifier(" << id->name << ")" << std::endl;
    } else if (auto* bin = dynamic_cast<BinaryExpr*>(expr)) {
        std::cout << pad << "BinaryExpr(" << bin->op.lexeme << ")" << std::endl;
        printExpr(bin->left.get(), indent + 1);
        printExpr(bin->right.get(), indent + 1);
    }
}

// 打印语句 AST
void printStmt(Stmt* stmt, int indent = 0) {
    std::string pad(indent * 2, ' ');
    if (auto* var = dynamic_cast<VarDeclStmt*>(stmt)) {
        std::cout << pad << "VarDeclStmt: " << var->name << std::endl;
        if (var->initializer) {
            std::cout << pad << "  init:" << std::endl;
            printExpr(var->initializer.get(), indent + 2);
        }
    } else if (auto* expr = dynamic_cast<ExprStmt*>(stmt)) {
        std::cout << pad << "ExprStmt:" << std::endl;
        printExpr(expr->expression.get(), indent + 1);
    }
}

int main() {
    // 新例子：简单表达式
    std::string code = "var x = 1 + 2 * 3;";

    std::cout << "=== RogueScript Parse Demo ===" << std::endl;
    std::cout << "Code: " << code << std::endl;

    // 1. 词法分析
    Lexer lexer(code);
    auto tokens = lexer.scanTokens();
    printTokens(tokens);

    // 2. 语法分析
    std::cout << "\n=== Parsing ===" << std::endl;
    Parser parser(code);
    auto stmts = parser.parse();

    if (parser.hasError()) {
        std::cout << "Parse error: " << parser.getError() << std::endl;
        return 1;
    }

    // 3. 打印 AST
    std::cout << "\n=== AST ===" << std::endl;
    for (size_t i = 0; i < stmts.size(); i++) {
        std::cout << "Statement[" << i << "]:" << std::endl;
        printStmt(stmts[i].get(), 1);
    }

    std::cout << "\nParse OK! Total statements: " << stmts.size() << std::endl;

    // 4. 执行
    std::cout << "\n=== Execute ===" << std::endl;
    Interpreter interpreter;
    interpreter.run(stmts);

    return 0;
}
