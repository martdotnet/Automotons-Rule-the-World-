#pragma once
#include "../expression/expression.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtReturn : Statement {
        Expression* expr;

        StmtReturn(Arena& arena, Pipe<TokenData>& tokens);
    };
} // namespace gram