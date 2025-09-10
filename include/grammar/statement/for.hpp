#pragma once
#include "../clause/headerc.hpp"
#include "../clause/headersimple.hpp"
#include "statement.hpp"
#include "../clause/blocks.hpp"
#include <variant>


namespace gram {
    struct StmtFor : Statement {
        std::variant<ForHeaderC*, ForHeaderSimple*> header;
        std::variant<Block*, Line*> stmts;

        StmtFor(Arena& arena, Pipe<TokenData>& tokens);
    };
} // namespace gram