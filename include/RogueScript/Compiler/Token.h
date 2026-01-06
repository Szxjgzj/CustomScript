#pragma once

#include <string>
#include <cstdint>

namespace RogueScript {

// Token类型枚举
enum class TokenType : uint8_t {
    // 单字符
    LeftParen, RightParen,     // ( )
    LeftBrace, RightBrace,     // { }
    LeftBracket, RightBracket, // [ ]
    Comma, Dot, Semicolon,     // , . ;
    Colon,                     // :

    // 运算符
    Plus, Minus, Star, Slash, Percent,  // + - * / %
    Bang, BangEqual,           // ! !=
    Equal, EqualEqual,         // = ==
    Greater, GreaterEqual,     // > >=
    Less, LessEqual,           // < <=
    And, Or,                   // && ||
    PlusPlus, MinusMinus,      // ++ --
    PlusEqual, MinusEqual,     // += -=
    StarEqual, SlashEqual,     // *= /=

    // 字面量
    Identifier,
    String,
    Number,

    // 关键字
    Var, Const, Func, Return,
    If, Else, For, While, Do,
    Switch, Case, Default, Break, Continue,
    Class, Extends, This, Super, New,
    True, False, Null,
    Import, Export, As,
    Coroutine, Yield, Wait,
    In,

    // 特殊
    Error,
    Eof
};

// Token结构
struct Token {
    TokenType type;
    std::string lexeme;
    int line;
    int column;

    Token() : type(TokenType::Eof), line(0), column(0) {}
    Token(TokenType t, const std::string& lex, int ln, int col)
        : type(t), lexeme(lex), line(ln), column(col) {}
};

// 获取Token类型名称
const char* getTokenTypeName(TokenType type);

} // namespace RogueScript
