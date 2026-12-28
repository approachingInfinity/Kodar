#pragma once

#include <string>
#include <variant>

namespace ToyInterpreter
{
    using Literal = std::variant<
        double,
        std::string,
        bool,
        std::monostate
    >;
}