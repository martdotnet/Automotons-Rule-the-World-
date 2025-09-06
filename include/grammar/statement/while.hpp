#pragma once
#include "../expression/expression.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtWhile : Statement {
        Expression* expr;
        std::vector<Statement*> stmts;

        StmtWhile(Arena& arena, Pipe<TokenData>& tokens);
    };
} // namespace gram