#pragma once
#include "../expression/expression.hpp"
#include "../expression/identifier.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtInit : Statement {
        Identifier* id;
        Expression* expr;

        StmtInit(Arena&, Pipe<TokenData>&);
    };
} // namespace gram