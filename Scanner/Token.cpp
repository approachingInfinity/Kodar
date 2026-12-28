#include "Token.hpp"
#include <utility>

namespace ToyInterpreter
{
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
            << " Token -> " << static_cast<int>(type)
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