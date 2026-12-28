#pragma once

#include <string>
#include <optional>
#include "Literal.hpp"

namespace ToyInterpreter
{
    enum class TokenType
    {
        // Single-character tokens
        LEFTPAREN,
        RIGHTPAREN,
        LEFTBRACE,
        RIGHTBRACE,
        COMMA,
        DOT,
        MINUS,
        PLUS,
        SEMICOLON,
        SLASH,
        STAR,

        // One or two character tokens
        BANG,
        BANGEQUAL,
        EQUAL,
        EQUALEQUAL,
        GREATER,
        GREATEREQUAL,
        LESS,
        LESSEQUAL,

        // Literals
        IDENTIFIER,
        STRING,
        NUMBER,

        // Keywords
        AND,
        CLASS,
        ELSE,
        FALSE,
        FUN,
        FOR,
        IF,
        NIL,
        OR,
        PRINT,
        RETURN,
        SUPER,
        THIS,
        TRUE,
        VAR,
        WHILE,

        EOF_TOKEN
    };

    class Token
    {
    public:
        std::string lexeme;
        TokenType type;
        std::optional<Literal> literal;
        int line;

        Token(
            std::string lexeme,
            TokenType type,
            std::optional<Literal> literal,
            int line
        );

        std::string toString() const;
    };
}