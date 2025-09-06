#pragma once
#include "../expression/expression.hpp"
#include "../clause/declare.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtLet : Statement {
        VarDeclare* var;
        Expression* expr;

        StmtLet(Arena& arena, Pipe<TokenData>& tokens);
    };
} // namespace gram