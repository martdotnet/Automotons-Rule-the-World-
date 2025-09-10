#pragma once
#include "expression.hpp"
#include "identifier.hpp"

namespace gram {
    struct ExpressionCall : Expression {
        Identifier* id;
        std::vector<Expression*> args;

        ExpressionCall(Arena&, Pipe<TokenData>&, Identifier*);
    };
} // namespace gram