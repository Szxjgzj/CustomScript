#include "RogueScript/Compiler/Lexer.h"

namespace RogueScript {

// 关键字映射表
std::unordered_map<std::string, TokenType> Lexer::s_keywords = {
    {"var", TokenType::Var},
    {"const", TokenType::Const},
    {"func", TokenType::Func},
    {"return", TokenType::Return},
    {"if", TokenType::If},
    {"else", TokenType::Else},
    {"for", TokenType::For},
    {"while", TokenType::While},
    {"do", TokenType::Do},
    {"switch", TokenType::Switch},
    {"case", TokenType::Case},
    {"default", TokenType::Default},
    {"break", TokenType::Break},
    {"continue", TokenType::Continue},
    {"class", TokenType::Class},
    {"extends", TokenType::Extends},
    {"this", TokenType::This},
    {"super", TokenType::Super},
    {"new", TokenType::New},
    {"true", TokenType::True},
    {"false", TokenType::False},
    {"null", TokenType::Null},
    {"import", TokenType::Import},
    {"export", TokenType::Export},
    {"as", TokenType::As},
    {"coroutine", TokenType::Coroutine},
    {"yield", TokenType::Yield},
    {"wait", TokenType::Wait},
    {"in", TokenType::In}
};

Lexer::Lexer(const std::string& source) : m_source(source) {}

bool Lexer::isAtEnd() const {
    return m_current >= m_source.length();
}

char Lexer::advance() {
    char c = m_source[m_current++];
    if (c == '\n') {
        m_line++;
        m_column = 1;
    } else {
        m_column++;
    }
    return c;
}

char Lexer::peek() const {
    if (isAtEnd()) return '\0';
    return m_source[m_current];
}

char Lexer::peekNext() const {
    if (m_current + 1 >= m_source.length()) return '\0';
    return m_source[m_current + 1];
}

bool Lexer::match(char expected) {
    if (isAtEnd()) return false;
    if (m_source[m_current] != expected) return false;
    advance();
    return true;
}

bool Lexer::isDigit(char c) const {
    return c >= '0' && c <= '9';
}

bool Lexer::isAlpha(char c) const {
    return (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') ||
           c == '_';
}

bool Lexer::isAlphaNumeric(char c) const {
    return isAlpha(c) || isDigit(c);
}

Token Lexer::makeToken(TokenType type) {
    std::string lexeme = m_source.substr(m_start, m_current - m_start);
    return Token(type, lexeme, m_line, m_column);
}

Token Lexer::errorToken(const std::string& message) {
    m_hasError = true;
    m_errorMsg = message;
    return Token(TokenType::Error, message, m_line, m_column);
}

void Lexer::skipWhitespace() {
    while (!isAtEnd()) {
        char c = peek();
        switch (c) {
            case ' ':
            case '\r':
            case '\t':
            case '\n':
                advance();
                break;
            case '/':
                if (peekNext() == '/') {
                    // 单行注释
                    while (peek() != '\n' && !isAtEnd()) advance();
                } else if (peekNext() == '*') {
                    // 多行注释
                    advance(); advance();
                    while (!isAtEnd()) {
                        if (peek() == '*' && peekNext() == '/') {
                            advance(); advance();
                            break;
                        }
                        advance();
                    }
                } else {
                    return;
                }
                break;
            default:
                return;
        }
    }
}

Token Lexer::scanString() {
    while (peek() != '"' && !isAtEnd()) {
        if (peek() == '\\' && peekNext() != '\0') {
            advance();
        }
        advance();
    }
    if (isAtEnd()) {
        return errorToken("Unterminated string.");
    }
    advance();
    return makeToken(TokenType::String);
}

Token Lexer::scanNumber() {
    while (isDigit(peek())) advance();
    if (peek() == '.' && isDigit(peekNext())) {
        advance();
        while (isDigit(peek())) advance();
    }
    return makeToken(TokenType::Number);
}

Token Lexer::scanIdentifier() {
    while (isAlphaNumeric(peek())) advance();
    std::string text = m_source.substr(m_start, m_current - m_start);
    auto it = s_keywords.find(text);
    TokenType type = (it != s_keywords.end()) ? it->second : TokenType::Identifier;
    return makeToken(type);
}

Token Lexer::scanToken() {
    skipWhitespace();
    m_start = m_current;
    if (isAtEnd()) return makeToken(TokenType::Eof);

    char c = advance();
    if (isAlpha(c)) return scanIdentifier();
    if (isDigit(c)) return scanNumber();

    switch (c) {
        case '(': return makeToken(TokenType::LeftParen);
        case ')': return makeToken(TokenType::RightParen);
        case '{': return makeToken(TokenType::LeftBrace);
        case '}': return makeToken(TokenType::RightBrace);
        case '[': return makeToken(TokenType::LeftBracket);
        case ']': return makeToken(TokenType::RightBracket);
        case ',': return makeToken(TokenType::Comma);
        case '.': return makeToken(TokenType::Dot);
        case ';': return makeToken(TokenType::Semicolon);
        case ':': return makeToken(TokenType::Colon);
        case '+':
            if (match('+')) return makeToken(TokenType::PlusPlus);
            if (match('=')) return makeToken(TokenType::PlusEqual);
            return makeToken(TokenType::Plus);
        case '-':
            if (match('-')) return makeToken(TokenType::MinusMinus);
            if (match('=')) return makeToken(TokenType::MinusEqual);
            return makeToken(TokenType::Minus);
        case '*':
            return makeToken(match('=') ? TokenType::StarEqual : TokenType::Star);
        case '/':
            return makeToken(match('=') ? TokenType::SlashEqual : TokenType::Slash);
        case '%': return makeToken(TokenType::Percent);
        case '!':
            return makeToken(match('=') ? TokenType::BangEqual : TokenType::Bang);
        case '=':
            return makeToken(match('=') ? TokenType::EqualEqual : TokenType::Equal);
        case '<':
            return makeToken(match('=') ? TokenType::LessEqual : TokenType::Less);
        case '>':
            return makeToken(match('=') ? TokenType::GreaterEqual : TokenType::Greater);
        case '&':
            if (match('&')) return makeToken(TokenType::And);
            break;
        case '|':
            if (match('|')) return makeToken(TokenType::Or);
            break;
        case '"': return scanString();
    }
    return errorToken("Unexpected character.");
}

Token Lexer::nextToken() {
    return scanToken();
}

std::vector<Token> Lexer::scanTokens() {
    std::vector<Token> tokens;
    while (!isAtEnd()) {
        tokens.push_back(scanToken());
        if (tokens.back().type == TokenType::Error) break;
    }
    tokens.push_back(makeToken(TokenType::Eof));
    return tokens;
}

} // namespace RogueScript
