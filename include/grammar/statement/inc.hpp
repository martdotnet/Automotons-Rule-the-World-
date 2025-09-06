#pragma once
#include "../expression/expression.hpp"
#include "../expression/identifier.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtInc : Statement {
        Identifier* id;
        Expression* expr;

        StmtInc(Arena& arena, Pipe<TokenData>& tokens);
    };
} // namespace gram