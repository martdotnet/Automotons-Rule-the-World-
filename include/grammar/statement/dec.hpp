#pragma once
#include "../expression/expression.hpp"
#include "../expression/identifier.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtDec : Statement {
        Identifier* id;
        Expression* expr;

        StmtDec(Arena&, Pipe<TokenData>&);
    };
} // namespace gram