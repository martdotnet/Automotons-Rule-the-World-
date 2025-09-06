#pragma once
#include "statement.hpp"
#include "../clause/declare.hpp"
#include <vector>

namespace gram {
    struct StmtDefine : Statement {
        VarDeclare* var;
        std::vector<VarDeclare*> params;
        std::vector<Statement*> stmts;

        StmtDefine(Arena&, Pipe<TokenData>&);
    };
} // namespace gram