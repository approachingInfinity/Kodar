#include "Token.hpp"
#include <sstream>
#include <type_traits>
#include <utility>

namespace ToyInterpreter
{
    std::string tokenTypeToString(TokenType type)
    {
        switch (type)
        {
        case TokenType::LEFTPAREN: return "LEFTPAREN";
        case TokenType::RIGHTPAREN: return "RIGHTPAREN";
        case TokenType::LEFTBRACE: return "LEFTBRACE";
        case TokenType::RIGHTBRACE: return "RIGHTBRACE";
        case TokenType::COMMA: return "COMMA";
        case TokenType::DOT: return "DOT";
        case TokenType::MINUS: return "MINUS";
        case TokenType::PLUS: return "PLUS";
        case TokenType::SEMICOLON: return "SEMICOLON";
        case TokenType::SLASH: return "SLASH";
        case TokenType::STAR: return "STAR";

        case TokenType::BANG: return "BANG";
        case TokenType::BANGEQUAL: return "BANGEQUAL";
        case TokenType::EQUAL: return "EQUAL";
        case TokenType::EQUALEQUAL: return "EQUALEQUAL";
        case TokenType::GREATER: return "GREATER";
        case TokenType::GREATEREQUAL: return "GREATEREQUAL";
        case TokenType::LESS: return "LESS";
        case TokenType::LESSEQUAL: return "LESSEQUAL";

        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::STRING: return "STRING";
        case TokenType::NUMBER: return "NUMBER";

        case TokenType::AND: return "AND";
        case TokenType::CLASS: return "CLASS";
        case TokenType::ELSE: return "ELSE";
        case TokenType::FALSE: return "FALSE";
        case TokenType::FUN: return "FUN";
        case TokenType::FOR: return "FOR";
        case TokenType::IF: return "IF";
        case TokenType::NIL: return "NIL";
        case TokenType::OR: return "OR";
        case TokenType::PRINT: return "PRINT";
        case TokenType::RETURN: return "RETURN";
        case TokenType::SUPER: return "SUPER";
        case TokenType::THIS: return "THIS";
        case TokenType::TRUE: return "TRUE";
        case TokenType::VAR: return "VAR";
        case TokenType::WHILE: return "WHILE";
        case TokenType::EOF_TOKEN: return "EOF";
        }

        return "UNKNOWN";
    }

    Token::Token(
        std::string lexeme,
        TokenType type,
        std::optional<Literal> literal,
        int line
    )
        : lexeme(std::move(lexeme)),
        type(type),
        literal(std::move(literal)),
        line(line)
    {
    }

    std::string Token::toString() const
    {
        std::ostringstream output;

        output << "Lexeme -> " << lexeme
            << " Token -> " << tokenTypeToString(type)
            << " Literal -> ";

        if (literal.has_value())
        {
            std::visit(
                [&output](const auto& value)
                {
                    using T = std::decay_t<decltype(value)>;

                    if constexpr (std::is_same_v<T, std::monostate>)
                        output << "nil";
                    else
                        output << value;
                },
                *literal
            );
        }
        else
        {
            output << "null";
        }

        return output.str();
    }
}