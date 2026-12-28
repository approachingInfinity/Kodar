#include <iostream>
#include "Scanner.hpp"

int main()
{
    std::string source = R"(
        var x = 10;
        var y = 20.5;
        print x + y;
    )";

    ToyInterpreter::Scanner scanner(source);

    const auto& tokens = scanner.scanTokens();

    for (const auto& token : tokens)
    {
        std::cout << token.lexeme
            << " | "
            << static_cast<int>(token.type)
            << " | "
            << token.line
            << '\n';
    }

    return 0;
}