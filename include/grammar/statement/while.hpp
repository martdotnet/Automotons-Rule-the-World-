#pragma once
#include "../expression/expression.hpp"
#include "statement.hpp"
#include "../clause/blocks.hpp"
#include <variant>

namespace gram {
    struct StmtWhile : Statement {
        Expression* expr;
        std::variant<Block*, Line*> stmts;

        StmtWhile(Arena& arena, Pipe<TokenData>& tokens);
    };
} // namespace gram