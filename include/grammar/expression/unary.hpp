#pragma once
#include "base.hpp"
#include "expression.hpp"

namespace gram {
    struct ExpressionUnary : Expression {
        // + or -
        OperatorType op;
        Expression* expr;

        ExpressionUnary(Arena&, Pipe<TokenData>&);
    };
} // namespace gram