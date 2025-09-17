#pragma once
#include "blocks.hpp"
#include <variant>

namespace gram {
    struct Else {
        std::variant<Block*, Line*> stmts;
        Position pos;

        Else(TokenContext& ctx) : pos(ctx.tokens.peek_real_token()->pos) {
            // else (already checked)
            ctx.tokens.consume_real_token();
            stmts = Block::parse_variant(ctx);
        }
    };
} // namespace gram
