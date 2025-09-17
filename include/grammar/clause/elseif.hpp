#pragma once
#include "grammar/clause/blocks.hpp"
#include "grammar/expression/expression.hpp"
#include <variant>

namespace gram {
    struct ElseIf {
        Expression* expr;
        std::variant<Block*, Line*> stmts;
        Position pos;

        ElseIf() = delete;
        ElseIf(TokenContext& ctx) : pos(ctx.tokens.peek_real_token()->pos) {
            // else if (already checked)
            ctx.tokens.consume_real_token();
            ctx.tokens.consume_real_token();
            // get expression
            expr = Expression::parse_variant(ctx);
            // then statements
            if (ctx.tokens.is_token(TokenType::COMMA)) {
                stmts = ctx.arena.alloc<Line>(ctx);
            }
            else if (ctx.tokens.is_token(TokenType::COLON)) {
                stmts = ctx.arena.alloc<Block>(ctx);
            }
        }

        static std::vector<ElseIf*> parse_multiple(TokenContext& ctx) {
            std::vector<ElseIf*> elifs;
            while (ctx.tokens.is_token(TokenType::ELSE, 0) &&
                   ctx.tokens.is_token(TokenType::IF, 1)) {
                elifs.push_back(ctx.arena.alloc<ElseIf>(ctx));
            }

            return elifs;
        }
    };
} // namespace gram