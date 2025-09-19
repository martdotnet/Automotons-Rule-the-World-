#pragma once
#include "contexts.hpp"
#include "pipe.hpp"
#include "tokenizer/tokens.hpp"
#include <string>

namespace gram {
    struct VarDeclare {
        std::string name;
        Position pos;

        VarDeclare(TokenContext& ctx) : pos(ctx.tokens.peek()->pos) {
            ctx.tokens.assert_token(token::TokenType::IDENTIFIER, "an indentifier");
            auto token = ctx.tokens.consume();
            name = token.value.value();
        }

        [[nodiscard]] std::string tostring() {
            return name;
        }
    };
} // namespace gram