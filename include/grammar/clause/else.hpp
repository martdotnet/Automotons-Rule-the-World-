#pragma once
#include "blocks.hpp"
#include <variant>

namespace gram {
    struct Else {
        std::variant<Block*, Line*> stmts;
        Position pos;

        Else(Arena& arena, Pipe<TokenData>& tokens) : pos(tokens.peek_real_token()->pos) {
            // else (already checked)
            tokens.consume_real_token();
            stmts = Block::parse_variant(arena, tokens);
        }
    };
} // namespace gram
