#pragma once
#include "../clause/else.hpp"
#include "../clause/elseif.hpp"
#include "statement.hpp"


namespace gram {
    struct StmtIf : Statement {
        Expression* expr;
        std::variant<Block*, Line*> stmts;
        std::vector<ElseIf*> elifs;
        Else* p_else;

        StmtIf(Arena& arena, Pipe<TokenData>& tokens);
    };
} // namespace gram