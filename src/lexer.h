#pragma once
#include <cctype>
#include <string>
#include <vector>

// The kinds of "words" Chai understands
enum class TokenType {
    Number, Identifier, String,
    Let, If, Else, While, Print,            // keywords
    Plus, Minus, Star, Slash,               // + - * /
    Equal, EqualEqual, BangEqual,           // = == !=
    Less, LessEqual, Greater, GreaterEqual, // < <= > >=
    LeftParen, RightParen, LeftBrace, RightBrace, Semicolon,
    End, Error
};

struct Token {
    TokenType type;
    std::string text;  // the exact characters, e.g. "42" or "x"
    int line;
};