#include "scanner.hpp"

#include <utility>
#include <string>

namespace ToyInterpreter
{
    // Keyword dictionary
    const std::unordered_map<std::string, TokenType> Scanner::keywords =
    {
        { "and", TokenType::AND },
        { "class", TokenType::CLASS },
        { "else", TokenType::ELSE },
        { "false", TokenType::FALSE },
        { "for", TokenType::FOR },
        { "fun", TokenType::FUN },
        { "if", TokenType::IF },
        { "nil", TokenType::NIL },
        { "or", TokenType::OR },
        { "print", TokenType::PRINT },
        { "return", TokenType::RETURN },
        { "super", TokenType::SUPER },
        { "this", TokenType::THIS },
        { "true", TokenType::TRUE },
        { "var", TokenType::VAR },
        { "while", TokenType::WHILE }
    };

    // Constructor
    Scanner::Scanner(std::string source)
        : source(std::move(source))
    {
    }

    // Scan all tokens
    const std::vector<Token>& Scanner::scanTokens()
    {
        while (!isAtEnd())
        {
            start = current;
            scanToken();
        }

        tokens.emplace_back(
            "",
            TokenType::EOF_TOKEN,
            std::nullopt,
            line
        );

        return tokens;
    }

    bool Scanner::isAtEnd() const
    {
        return current >= static_cast<int>(source.length());
    }

    char Scanner::advance()
    {
        return source[current++];
    }

    char Scanner::peek() const
    {
        if (isAtEnd())
            return '\0';

        return source[current];
    }

    char Scanner::peekNext() const
    {
        if (current + 1 >= static_cast<int>(source.length()))
            return '\0';

        return source[current + 1];
    }

    bool Scanner::match(char expected)
    {
        if (isAtEnd())
            return false;

        if (source[current] != expected)
            return false;

        current++;
        return true;
    }

    bool Scanner::isDigit(char c) const
    {
        return c >= '0' && c <= '9';
    }

    bool Scanner::isAlpha(char c) const
    {
        return (c >= 'a' && c <= 'z') ||
            (c >= 'A' && c <= 'Z') ||
            c == '_';
    }

    bool Scanner::isAlphaNumeric(char c) const
    {
        return isAlpha(c) || isDigit(c);
    }

    void Scanner::scanToken()
    {
        char c = advance();

        switch (c)
        {
        case '(':
            addToken(TokenType::LEFTPAREN);
            break;

        case ')':
            addToken(TokenType::RIGHTPAREN);
            break;

        case '{':
            addToken(TokenType::LEFTBRACE);
            break;

        case '}':
            addToken(TokenType::RIGHTBRACE);
            break;

        case '*':
            addToken(TokenType::STAR);
            break;

        case '-':
            addToken(TokenType::MINUS);
            break;

        case '+':
            addToken(TokenType::PLUS);
            break;

        case ';':
            addToken(TokenType::SEMICOLON);
            break;

        case '.':
            addToken(TokenType::DOT);
            break;

        case ',':
            addToken(TokenType::COMMA);
            break;

        case '"':
            stringLiteral();
            break;

        case '!':
            addToken(
                match('=') ?
                TokenType::BANGEQUAL :
                TokenType::BANG
            );
            break;

        case '=':
            addToken(
                match('=') ?
                TokenType::EQUALEQUAL :
                TokenType::EQUAL
            );
            break;

        case '<':
            addToken(
                match('=') ?
                TokenType::LESSEQUAL :
                TokenType::LESS
            );
            break;

        case '>':
            addToken(
                match('=') ?
                TokenType::GREATEREQUAL :
                TokenType::GREATER
            );
            break;

        case '/':
            if (match('/'))
            {
                while (peek() != '\n' && !isAtEnd())
                    advance();
            }
            else
            {
                addToken(TokenType::SLASH);
            }
            break;

        case '\n':
            line++;
            break;

        case ' ':
        case '\r':
        case '\t':
            break;

        default:
            if (isDigit(c))
            {
                number();
            }
            else if (isAlpha(c))
            {
                identifier();
            }
            break;
        }
    }

    void Scanner::stringLiteral()
    {
        while (peek() != '"' && !isAtEnd())
        {
            if (peek() == '\n')
                line++;

            advance();
        }

        // Handle unterminated strings.
        if (isAtEnd())
            return;

        // Consume closing quotation mark.
        advance();

        std::string value = source.substr(
            start + 1,
            current - start - 2
        );

        addToken(TokenType::STRING, Literal{ std::move(value) });
    }

    void Scanner::number()
    {
        while (isDigit(peek()))
            advance();

        // Decimal portion
        if (peek() == '.' && isDigit(peekNext()))
        {
            advance();

            while (isDigit(peek()))
                advance();
        }

        double value = std::stod(
            source.substr(start, current - start)
        );

        addToken(TokenType::NUMBER, Literal{ value });
    }

    void Scanner::identifier()
    {
        while (isAlphaNumeric(peek()))
            advance();

        std::string text = source.substr(
            start,
            current - start
        );

        auto it = keywords.find(text);

        TokenType type = TokenType::IDENTIFIER;

        if (it != keywords.end())
            type = it->second;

        addToken(type);
    }

    void Scanner::addToken(TokenType type)
    {
        tokens.emplace_back(
            source.substr(start, current - start),
            type,
            std::nullopt,
            line
        );
    }

    void Scanner::addToken(TokenType type, Literal literal)
    {
        tokens.emplace_back(
            source.substr(start, current - start),
            type,
            std::move(literal),
            line
        );
    }
}