#pragma once
#include "arena.hpp"
#include "pipe.hpp"
#include "tokenizer/tokens.hpp"
#include <string>

namespace gram {
    struct VarDeclare {
        std::string name;
        Position pos;

        VarDeclare(Arena& arena, Pipe<token::TokenData>& tokens)
            : pos(tokens.peek_real_token()->pos) {
            tokens.assert_token(token::TokenType::IDENTIFIER, "an indentifier");
            auto token = tokens.consume_real_token();
            name = token.value.value();
        }

        [[nodiscard]] static std::string tostring(gram::VarDeclare* decl) {
            return decl->name;
        }
    };
} // namespace gram