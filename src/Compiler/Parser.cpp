#include "RogueScript/Compiler/Parser.h"

namespace RogueScript {

Parser::Parser(const std::string& source) : m_lexer(source) {
    advance();
}

void Parser::advance() {
    m_previous = m_current;
    m_current = m_lexer.nextToken();
}

bool Parser::check(TokenType type) const {
    return m_current.type == type;
}

bool Parser::match(TokenType type) {
    if (!check(type)) return false;
    advance();
    return true;
}

Token Parser::consume(TokenType type, const std::string& message) {
    if (check(type)) {
        advance();
        return m_previous;
    }
    error(message);
    return Token();
}

void Parser::error(const std::string& message) {
    m_hasError = true;
    m_errorMsg = "Line " + std::to_string(m_current.line) + ": " + message;
}



StmtList Parser::parse() {
    StmtList stmts;
    while (!check(TokenType::Eof) && !m_hasError) {
        stmts.push_back(declaration());
    }
    return stmts;
}

StmtPtr Parser::declaration() {
    if (match(TokenType::Var)) return varDeclaration();
    if (match(TokenType::Func)) return funcDeclaration();
    return statement();
}



StmtPtr Parser::varDeclaration() {
    Token name = consume(TokenType::Identifier, "Expect variable name.");
    ExprPtr init = nullptr;
    if (match(TokenType::Equal)) {
        init = expression();
    }
    consume(TokenType::Semicolon, "Expect ';' after variable declaration.");
    return std::make_unique<VarDeclStmt>(name.lexeme, std::move(init));
}

StmtPtr Parser::statement() {
    if (match(TokenType::If)) return ifStatement();
    if (match(TokenType::While)) return whileStatement();
    if (match(TokenType::Return)) return returnStatement();
    if (match(TokenType::LeftBrace)) return blockStatement();
    return expressionStatement();
}



StmtPtr Parser::expressionStatement() {
    ExprPtr expr = expression();
    consume(TokenType::Semicolon, "Expect ';' after expression.");
    return std::make_unique<ExprStmt>(std::move(expr));
}

StmtPtr Parser::blockStatement() {
    StmtList stmts;
    while (!check(TokenType::RightBrace) && !check(TokenType::Eof)) {
        stmts.push_back(declaration());
    }
    consume(TokenType::RightBrace, "Expect '}' after block.");
    return std::make_unique<BlockStmt>(std::move(stmts));
}



StmtPtr Parser::ifStatement() {
    consume(TokenType::LeftParen, "Expect '(' after 'if'.");
    ExprPtr cond = expression();
    consume(TokenType::RightParen, "Expect ')' after condition.");
    StmtPtr then_ = statement();
    StmtPtr else_ = nullptr;
    if (match(TokenType::Else)) {
        else_ = statement();
    }
    auto stmt = std::make_unique<IfStmt>();
    stmt->condition = std::move(cond);
    stmt->thenBranch = std::move(then_);
    stmt->elseBranch = std::move(else_);
    return stmt;
}

StmtPtr Parser::whileStatement() {
    consume(TokenType::LeftParen, "Expect '(' after 'while'.");
    ExprPtr cond = expression();
    consume(TokenType::RightParen, "Expect ')' after condition.");
    StmtPtr body = statement();
    auto stmt = std::make_unique<WhileStmt>();
    stmt->condition = std::move(cond);
    stmt->body = std::move(body);
    return stmt;
}



StmtPtr Parser::returnStatement() {
    ExprPtr value = nullptr;
    if (!check(TokenType::Semicolon)) {
        value = expression();
    }
    consume(TokenType::Semicolon, "Expect ';' after return.");
    return std::make_unique<ReturnStmt>(std::move(value));
}

StmtPtr Parser::forStatement() {
    return nullptr; // TODO
}

StmtPtr Parser::funcDeclaration() {
    Token name = consume(TokenType::Identifier, "Expect function name.");
    consume(TokenType::LeftParen, "Expect '(' after function name.");
    std::vector<std::string> params;
    if (!check(TokenType::RightParen)) {
        do {
            Token param = consume(TokenType::Identifier, "Expect parameter name.");
            params.push_back(param.lexeme);
        } while (match(TokenType::Comma));
    }
    consume(TokenType::RightParen, "Expect ')' after parameters.");
    consume(TokenType::LeftBrace, "Expect '{' before function body.");
    StmtPtr body = blockStatement();
    auto func = std::make_unique<FuncDeclStmt>();
    func->name = name.lexeme;
    func->params = std::move(params);
    func->body = std::move(body);
    return func;
}



ExprPtr Parser::expression() {
    return assignment();
}

ExprPtr Parser::assignment() {
    ExprPtr expr = logicOr();
    if (match(TokenType::Equal)) {
        ExprPtr value = assignment();
        if (auto* id = dynamic_cast<IdentifierExpr*>(expr.get())) {
            return std::make_unique<AssignExpr>(id->name, std::move(value));
        }
        error("Invalid assignment target.");
    }
    return expr;
}



ExprPtr Parser::logicOr() {
    ExprPtr expr = logicAnd();
    while (match(TokenType::Or)) {
        Token op = m_previous;
        ExprPtr right = logicAnd();
        expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
    }
    return expr;
}

ExprPtr Parser::logicAnd() {
    ExprPtr expr = equality();
    while (match(TokenType::And)) {
        Token op = m_previous;
        ExprPtr right = equality();
        expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
    }
    return expr;
}



ExprPtr Parser::equality() {
    ExprPtr expr = comparison();
    while (match(TokenType::BangEqual) || match(TokenType::EqualEqual)) {
        Token op = m_previous;
        ExprPtr right = comparison();
        expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
    }
    return expr;
}

ExprPtr Parser::comparison() {
    ExprPtr expr = term();
    while (match(TokenType::Greater) || match(TokenType::GreaterEqual) ||
           match(TokenType::Less) || match(TokenType::LessEqual)) {
        Token op = m_previous;
        ExprPtr right = term();
        expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
    }
    return expr;
}



ExprPtr Parser::term() {
    ExprPtr expr = factor();
    while (match(TokenType::Plus) || match(TokenType::Minus)) {
        Token op = m_previous;
        ExprPtr right = factor();
        expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
    }
    return expr;
}

ExprPtr Parser::factor() {
    ExprPtr expr = unary();
    while (match(TokenType::Star) || match(TokenType::Slash)) {
        Token op = m_previous;
        ExprPtr right = unary();
        expr = std::make_unique<BinaryExpr>(std::move(expr), op, std::move(right));
    }
    return expr;
}



ExprPtr Parser::unary() {
    if (match(TokenType::Bang) || match(TokenType::Minus)) {
        Token op = m_previous;
        ExprPtr right = unary();
        return std::make_unique<UnaryExpr>(op, std::move(right));
    }
    return call();
}

ExprPtr Parser::call() {
    ExprPtr expr = primary();
    while (true) {
        if (match(TokenType::LeftParen)) {
            ExprList args;
            if (!check(TokenType::RightParen)) {
                do {
                    args.push_back(expression());
                } while (match(TokenType::Comma));
            }
            consume(TokenType::RightParen, "Expect ')' after arguments.");
            expr = std::make_unique<CallExpr>(std::move(expr), std::move(args));
        } else {
            break;
        }
    }
    return expr;
}



ExprPtr Parser::primary() {
    if (match(TokenType::Number) || match(TokenType::String) ||
        match(TokenType::True) || match(TokenType::False) || match(TokenType::Null)) {
        return std::make_unique<LiteralExpr>(m_previous);
    }
    if (match(TokenType::Identifier)) {
        return std::make_unique<IdentifierExpr>(m_previous.lexeme);
    }
    if (match(TokenType::LeftParen)) {
        ExprPtr expr = expression();
        consume(TokenType::RightParen, "Expect ')' after expression.");
        return expr;
    }
    error("Expect expression.");
    return nullptr;
}

} // namespace RogueScript
