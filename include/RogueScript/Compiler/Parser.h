#pragma once

#include "Lexer.h"
#include "AST.h"
#include <string>
#include <vector>

namespace RogueScript {

class Parser {
public:
    explicit Parser(const std::string& source);

    StmtList parse();

    bool hasError() const { return m_hasError; }
    const std::string& getError() const { return m_errorMsg; }

private:
    Lexer m_lexer;
    Token m_current;
    Token m_previous;
    bool m_hasError = false;
    std::string m_errorMsg;

    // 辅助方法
    void advance();
    bool check(TokenType type) const;
    bool match(TokenType type);
    Token consume(TokenType type, const std::string& message);
    void error(const std::string& message);

    // 语句解析
    StmtPtr declaration();
    StmtPtr varDeclaration();
    StmtPtr statement();
    StmtPtr expressionStatement();
    StmtPtr blockStatement();
    StmtPtr ifStatement();
    StmtPtr whileStatement();
    StmtPtr forStatement();
    StmtPtr returnStatement();
    StmtPtr funcDeclaration();

    // 表达式解析
    ExprPtr expression();
    ExprPtr assignment();
    ExprPtr logicOr();
    ExprPtr logicAnd();
    ExprPtr equality();
    ExprPtr comparison();
    ExprPtr term();
    ExprPtr factor();
    ExprPtr unary();
    ExprPtr call();
    ExprPtr primary();
};

} // namespace RogueScript
