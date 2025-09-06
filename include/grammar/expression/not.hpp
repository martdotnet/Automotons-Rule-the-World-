#pragma once
#include "expression.hpp"

namespace gram {
    struct ExpressionNot : Expression {
        Expression* expr;

        ExpressionNot(Arena& arena, Pipe<TokenData>& tokens);
    };
} // namespace gram