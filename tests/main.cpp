#include <iostream>
#include "RogueScript/Compiler/Lexer.h"
#include "RogueScript/Compiler/Parser.h"

using namespace RogueScript;

int main() {
    std::string code = R"(
        var x = 10;
        var y = 20;

        func add(a, b) {
            return a + b;
        }

        var result = add(x, y);
    )";

    std::cout << "=== RogueScript Test ===" << std::endl;

    // 测试词法分析
    Lexer lexer(code);
    auto tokens = lexer.scanTokens();

    std::cout << "Tokens: " << tokens.size() << std::endl;

    // 测试语法分析
    Parser parser(code);
    auto stmts = parser.parse();

    if (parser.hasError()) {
        std::cout << "Parse error: " << parser.getError() << std::endl;
    } else {
        std::cout << "Statements: " << stmts.size() << std::endl;
        std::cout << "Parse OK!" << std::endl;
    }

    return 0;
}
