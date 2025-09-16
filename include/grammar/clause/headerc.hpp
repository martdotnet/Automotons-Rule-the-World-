#pragma once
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

        ForHeaderC(std::variant<StmtInit*, StmtLet*> init, Arena& arena, Pipe<TokenData>& tokens)
            : init(init) {
            tokens.assert_token(TokenType::SEMI, "';'");
            tokens.consume_real_token();
            expr = Expression::parse_variant(arena, tokens);
            tokens.assert_token(TokenType::SEMI, "';'");
            tokens.consume_real_token();

            tokens.assert_has_token(
                "Expected increment, decrement, or initialization clause in for header");
            auto token = tokens.peek_real_token().value();
            switch (token.type) {
                case TokenType::INC: // StmtInc
                    end = arena.alloc<StmtInc>(arena, tokens);
                    break;
                case TokenType::DEC: // StmtDec
                    end = arena.alloc<StmtDec>(arena, tokens);
                    break;
                case TokenType::IDENTIFIER: // StmtInit
                    end = arena.alloc<StmtInit>(arena, tokens);
                    break;
                default:
                    tokens.token_error(
                        "Expected increment, decrement, or initialzation clause in for header");
            }
        }
    };
} // namespace gram