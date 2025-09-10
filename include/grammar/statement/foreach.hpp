#pragma once
#include "../clause/declare.hpp"
#include "../clause/blocks.hpp"
#include "../expression/identifier.hpp"
#include "statement.hpp"
#include <variant>

namespace gram {
    struct StmtForeach : Statement {
        VarDeclare* var;
        Identifier* id;
        std::variant<Block*, Line*> stmts;

        StmtForeach(Arena& arena, Pipe<TokenData>& tokens);
    };
} // namespace gram