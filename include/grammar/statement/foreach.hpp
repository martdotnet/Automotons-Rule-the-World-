#pragma once
#include "../clause/declare.hpp"
#include "../expression/identifier.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtForeach : Statement {
        VarDeclare* var;
        Identifier* id;
        std::vector<Statement*> stmts;

        StmtForeach(Arena& arena, Pipe<TokenData>& tokens);
    };
} // namespace gram