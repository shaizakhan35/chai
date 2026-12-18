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

// The lexer walks through the code one character at a time and groups
// characters into tokens, like splitting a sentence into words.
class Lexer {
public:
    explicit Lexer(const std::string& source) : src(source) {}

    // Keep asking for the next token until we reach the end (or an error)
    std::vector<Token> tokenize() {
        std::vector<Token> tokens;
        while (true) {
            Token t = next();
            tokens.push_back(t);
            if (t.type == TokenType::End || t.type == TokenType::Error) break;
        }
        return tokens;
    }

private:
    std::string src;   // the whole program as text
    size_t pos = 0;    // where our "finger" is
    int line = 1;      // which line we're on

    // look at the current character without moving (returns '\0' at the end)
    char peek() const { return pos < src.size() ? src[pos] : '\0'; }
    // read the current character and move forward one
    char advance() { return src[pos++]; }

    // Jump over anything that isn't part of a token
    void skipSpacesAndComments() {
        while (true) {
            char c = peek();
            if (c == ' ' || c == '\t' || c == '\r') {
                advance();                 // a space or tab: skip it
            } else if (c == '\n') {
                line++;                    // new line: count it, then skip it
                advance();
            } else if (c == '/' && pos + 1 < src.size() && src[pos + 1] == '/') {
                // a comment: skip everything until the end of the line
                while (peek() != '\n' && peek() != '\0') advance();
            } else {
                break;                     // found something real, stop skipping
            }
        }
    }

    // Simple character checks
    bool isDigit(char c) { return c >= '0' && c <= '9'; }
    bool isLetter(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'; }

    // Make a token from the text between 'start' and where the finger is now
    Token make(TokenType type, size_t start) {
        return {type, src.substr(start, pos - start), line};
    }

    // A number: keep reading digits
    Token number(size_t start) {
        while (isDigit(peek())) advance();
        return make(TokenType::Number, start);
    }

    // A word: keep reading letters/digits, then check if it's a keyword
    Token word(size_t start) {
        while (isLetter(peek()) || isDigit(peek())) advance();
        std::string text = src.substr(start, pos - start);
        if (text == "let") return make(TokenType::Let, start);
        if (text == "if") return make(TokenType::If, start);
        if (text == "else") return make(TokenType::Else, start);
        if (text == "while") return make(TokenType::While, start);
        if (text == "print") return make(TokenType::Print, start);
        return make(TokenType::Identifier, start);
    }

    // If the next character is 'expected', eat it and say yes
    bool match(char expected) {
        if (peek() != expected) return false;
        advance();
        return true;
    }
    
     // A string: read until the closing quote
    Token readString(size_t start) {
        while (peek() != '"' && peek() != '\0') {
            if (peek() == '\n') line++;   // strings may span lines
            advance();
        }
        if (peek() == '\0') return {TokenType::Error, "string is missing its closing quote", line};
        advance();  // eat the closing quote
        // keep only what's between the quotes
        return {TokenType::String, src.substr(start + 1, pos - start - 2), line};
    }
    
    Token next() {
        skipSpacesAndComments();
        if (pos >= src.size()) return {TokenType::End, "", line};
        size_t start = pos;   // remember where this token begins
        char c = advance();

        if (isDigit(c)) return number(start);
        if (isLetter(c)) return word(start);
        if (c == '"') return readString(start);

        switch (c) {
            // one-character symbols
            case '+': return make(TokenType::Plus, start);
            case '-': return make(TokenType::Minus, start);
            case '*': return make(TokenType::Star, start);
            case '/': return make(TokenType::Slash, start);
            case '(': return make(TokenType::LeftParen, start);
            case ')': return make(TokenType::RightParen, start);
            case '{': return make(TokenType::LeftBrace, start);
            case '}': return make(TokenType::RightBrace, start);
            case ';': return make(TokenType::Semicolon, start);

            // symbols that might be one OR two characters
            case '=': return make(match('=') ? TokenType::EqualEqual : TokenType::Equal, start);
            case '<': return make(match('=') ? TokenType::LessEqual : TokenType::Less, start);
            case '>': return make(match('=') ? TokenType::GreaterEqual : TokenType::Greater, start);
            case '!':
                if (match('=')) return make(TokenType::BangEqual, start);
                break;  // a lone '!' isn't valid in Chai
        }

        // anything else we don't know yet
        return {TokenType::Error, std::string("unexpected character '") + c + "'", line};
    
    }
};