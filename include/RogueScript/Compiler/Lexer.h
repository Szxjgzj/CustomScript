#pragma once

#include "Token.h"
#include <string>
#include <vector>
#include <unordered_map>

namespace RogueScript {

class Lexer {
public:
    explicit Lexer(const std::string& source);

    // 扫描所有Token
    std::vector<Token> scanTokens();

    // 获取下一个Token
    Token nextToken();

    // 查看当前Token（不消费）
    Token peekToken();

    // 是否到达末尾
    bool isAtEnd() const;

    // 错误信息
    bool hasError() const { return m_hasError; }
    const std::string& getError() const { return m_errorMsg; }

private:
    std::string m_source;
    size_t m_start = 0;
    size_t m_current = 0;
    int m_line = 1;
    int m_column = 1;

    bool m_hasError = false;
    std::string m_errorMsg;

    static std::unordered_map<std::string, TokenType> s_keywords;

    // 扫描方法
    Token scanToken();
    char advance();
    char peek() const;
    char peekNext() const;
    bool match(char expected);

    // Token创建
    Token makeToken(TokenType type);
    Token errorToken(const std::string& message);

    // 具体扫描
    Token scanString();
    Token scanNumber();
    Token scanIdentifier();

    // 辅助
    void skipWhitespace();
    bool isDigit(char c) const;
    bool isAlpha(char c) const;
    bool isAlphaNumeric(char c) const;
};

} // namespace RogueScript
