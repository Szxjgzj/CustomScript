#include "RogueScript/Runtime/Interpreter.h"

namespace RogueScript {

void Interpreter::run(const StmtList& stmts) {
    for (const auto& stmt : stmts) {
        execute(stmt.get());
    }
}

void Interpreter::execute(Stmt* stmt) {
    if (auto* var = dynamic_cast<VarDeclStmt*>(stmt)) {
        // var x = expr;
        double val = 0;
        if (var->initializer) {
            val = evaluate(var->initializer.get());
        }
        m_variables[var->name] = val;
        std::cout << "var " << var->name << " = " << val << std::endl;
    }
    else if (auto* exprStmt = dynamic_cast<ExprStmt*>(stmt)) {
        double val = evaluate(exprStmt->expression.get());
        std::cout << "=> " << val << std::endl;
    }
}

double Interpreter::evaluate(Expr* expr) {
    if (auto* lit = dynamic_cast<LiteralExpr*>(expr)) {
        return std::stod(lit->value.lexeme);
    }
    else if (auto* id = dynamic_cast<IdentifierExpr*>(expr)) {
        return m_variables[id->name];
    }
    else if (auto* bin = dynamic_cast<BinaryExpr*>(expr)) {
        double left = evaluate(bin->left.get());
        double right = evaluate(bin->right.get());

        switch (bin->op.type) {
            case TokenType::Plus:  return left + right;
            case TokenType::Minus: return left - right;
            case TokenType::Star:  return left * right;
            case TokenType::Slash: return left / right;
            default: return 0;
        }
    }
    return 0;
}

} // namespace RogueScript
