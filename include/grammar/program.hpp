#pragma once
#include "./statement/statement.hpp"
#include "pipe.hpp"
#include "tokenizer/tokens.hpp"
#include "arena.hpp"

namespace gram {
    struct Program {
        std::vector<Statement*> stmts;

        Program(Arena& arena, Pipe<TokenData>& tokens) {
            stmts = Statement::parse_multiple(arena, tokens);
        }
    };
} // namespace gram