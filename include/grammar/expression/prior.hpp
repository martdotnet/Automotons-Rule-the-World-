#pragma once
#include "expression.hpp"

namespace gram {
    struct ExpressionPrior : Expression {
        Expression* expr;

        ExpressionPrior(Arena&, Pipe<TokenData>&);
    };
} // namespace gram