#pragma once
#include "base.hpp"
#include "expression.hpp"

namespace gram {
    struct Literal : Expression {
        VarType type;
        std::string value;

        Literal(Pipe<TokenData>&, VarType type);
    };
} // namespace gram