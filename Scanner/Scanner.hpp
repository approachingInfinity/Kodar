#pragma once

#include <string>
#include <vector>
#include <unordered_map>

#include "Token.hpp"

namespace ToyInterpreter
{
    class Scanner
    {
    private:
        int current = 0;
        int start = 0;
        int line = 1;

        std::vector<Token> tokens;
        std::string source;

        static const std::unordered_map<std::string, TokenType> keywords;

        bool isAtEnd() const;

        char advance();
        char peek() const;
        char peekNext() const;

        bool match(char expected);

        bool isDigit(char c) const;
        bool isAlpha(char c) const;
        bool isAlphaNumeric(char c) const;

        void scanToken();

        void stringLiteral();
        void number();
        void identifier();

        void addToken(TokenType type);
        void addToken(TokenType type, Literal literal);

    public:
        explicit Scanner(std::string source);

        const std::vector<Token>& scanTokens();
    };
}