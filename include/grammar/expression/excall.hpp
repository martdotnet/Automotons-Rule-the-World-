#pragma once
#include "expression.hpp"
#include "identifier.hpp"

namespace gram {
    struct ExpressionCall : Expression {
        Identifier* id;
        std::vector<Identifier*> args;

        ExpressionCall(Arena&, Pipe<TokenData>&);
    };
} // namespace gram