#include <iostream>
#include <string>
#include "Scanner.hpp"

int main()
{
    std::string source;
    std::string input;

    std::cout << "Kodar Interpreter\n";
    std::cout << "Enter your code (type END to finish):\n\n";

    while (std::getline(std::cin, input))
    {
        if (input == "END")
            break;

        source += input + '\n';
    }

    ToyInterpreter::Scanner scanner(source);

    const auto& tokens = scanner.scanTokens();

    std::cout << "\n--- Tokens ---\n";

    for (const auto& token : tokens)
    {
        std::cout << token.toString() << '\n';
    }

    return 0;
}