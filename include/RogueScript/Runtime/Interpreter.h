#pragma once

#include "../Compiler/AST.h"
#include "../Core/Value.h"
#include <unordered_map>
#include <string>
#include <iostream>

namespace RogueScript {

class Interpreter {
public:
    void run(const StmtList& stmts);

private:
    // 变量存储
    std::unordered_map<std::string, double> m_variables;

    // 执行语句
    void execute(Stmt* stmt);

    // 计算表达式
    double evaluate(Expr* expr);
};

} // namespace RogueScript
