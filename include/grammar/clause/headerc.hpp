#pragma once
#include "arena.hpp"
#include "grammar/expression/expression.hpp"
#include "grammar/statement/dec.hpp"
#include "grammar/statement/inc.hpp"
#include "grammar/statement/init.hpp"
#include "grammar/statement/let.hpp"
#include <variant>


namespace gram {
    struct ForHeaderC {
        std::variant<StmtInit*, StmtLet*> init;
        Expression* expr;
        std::variant<StmtInit*, StmtInc*, StmtDec*> end;

        ForHeaderC(std::variant<StmtInit*, StmtLet*> init, TokenContext& ctx) : init(init) {
            ctx.tokens.assert_token(TokenType::SEMI, "';'");
            ctx.tokens.consume_real_token();
            expr = Expression::parse_variant(ctx);
            ctx.tokens.assert_token(TokenType::SEMI, "';'");
            ctx.tokens.consume_real_token();

            ctx.tokens.assert_has_token(
                "Expected increment, decrement, or initialization clause in for header");
            auto token = ctx.tokens.peek_real_token().value();
            switch (token.type) {
                case TokenType::INC: // StmtInc
                    end = ctx.arena.alloc<StmtInc>(ctx);
                    break;
                case TokenType::DEC: // StmtDec
                    end = ctx.arena.alloc<StmtDec>(ctx);
                    break;
                case TokenType::IDENTIFIER: // StmtInit
                    end = ctx.arena.alloc<StmtInit>(ctx);
                    break;
                default:
                    ctx.tokens.token_error(
                        "Expected increment, decrement, or initialzation clause in for header");
            }
        }
    };
} // namespace gram