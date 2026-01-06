#pragma once

#include "Token.h"
#include <memory>
#include <vector>
#include <string>

namespace RogueScript {

struct Expr;
struct Stmt;

using ExprPtr = std::unique_ptr<Expr>;
using StmtPtr = std::unique_ptr<Stmt>;
using ExprList = std::vector<ExprPtr>;
using StmtList = std::vector<StmtPtr>;

struct Expr {
    int line = 0;
    virtual ~Expr() = default;
};

struct Stmt {
    int line = 0;
    virtual ~Stmt() = default;
};

// 表达式节点
struct LiteralExpr : Expr {
    Token value;
    explicit LiteralExpr(Token val) : value(std::move(val)) {}
};

struct IdentifierExpr : Expr {
    std::string name;
    explicit IdentifierExpr(std::string n) : name(std::move(n)) {}
};

struct UnaryExpr : Expr {
    Token op;
    ExprPtr operand;
    UnaryExpr(Token o, ExprPtr expr)
        : op(std::move(o)), operand(std::move(expr)) {}
};

struct BinaryExpr : Expr {
    ExprPtr left;
    Token op;
    ExprPtr right;
    BinaryExpr(ExprPtr l, Token o, ExprPtr r)
        : left(std::move(l)), op(std::move(o)), right(std::move(r)) {}
};

struct AssignExpr : Expr {
    std::string name;
    ExprPtr value;
    AssignExpr(std::string n, ExprPtr v)
        : name(std::move(n)), value(std::move(v)) {}
};

struct CallExpr : Expr {
    ExprPtr callee;
    ExprList arguments;
    CallExpr(ExprPtr c, ExprList args)
        : callee(std::move(c)), arguments(std::move(args)) {}
};

struct GetExpr : Expr {
    ExprPtr object;
    std::string name;
    GetExpr(ExprPtr obj, std::string n)
        : object(std::move(obj)), name(std::move(n)) {}
};

struct IndexExpr : Expr {
    ExprPtr object;
    ExprPtr index;
    IndexExpr(ExprPtr obj, ExprPtr idx)
        : object(std::move(obj)), index(std::move(idx)) {}
};

struct ArrayExpr : Expr {
    ExprList elements;
    explicit ArrayExpr(ExprList elems) : elements(std::move(elems)) {}
};



// 语句节点
struct ExprStmt : Stmt {
    ExprPtr expression;
    explicit ExprStmt(ExprPtr expr) : expression(std::move(expr)) {}
};

struct VarDeclStmt : Stmt {
    std::string name;
    ExprPtr initializer;
    bool isConst;
    VarDeclStmt(std::string n, ExprPtr init, bool c = false)
        : name(std::move(n)), initializer(std::move(init)), isConst(c) {}
};

struct BlockStmt : Stmt {
    StmtList statements;
    explicit BlockStmt(StmtList stmts) : statements(std::move(stmts)) {}
};


struct IfStmt : Stmt {
    ExprPtr condition;
    StmtPtr thenBranch;
    StmtPtr elseBranch;
};

struct WhileStmt : Stmt {
    ExprPtr condition;
    StmtPtr body;
};

struct ForStmt : Stmt {
    StmtPtr initializer;
    ExprPtr condition;
    ExprPtr increment;
    StmtPtr body;
};

struct ReturnStmt : Stmt {
    ExprPtr value;
    explicit ReturnStmt(ExprPtr val) : value(std::move(val)) {}
};

struct FuncDeclStmt : Stmt {
    std::string name;
    std::vector<std::string> params;
    StmtPtr body;
    bool isCoroutine = false;
};

} // namespace RogueScript
