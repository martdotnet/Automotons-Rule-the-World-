#pragma once
#include "blocks.hpp"
#include <variant>

namespace gram {
    struct Else {
        std::variant<Block*, Line*> stmts;
        Position pos;

        Else(TokenContext& ctx) : pos(ctx.tokens.consume().pos) {
            stmts = Block::parse_variant(ctx);
        }
    };
} // namespace gram
