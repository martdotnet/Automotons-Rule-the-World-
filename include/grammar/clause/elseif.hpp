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
        ElseIf(Arena& arena, Pipe<TokenData>& tokens) : pos(tokens.peek_real_token()->pos) {
            // else if (already checked)
            tokens.consume_real_token();
            tokens.consume_real_token();
            // get expression
            expr = Expression::parse_variant(arena, tokens);
            // then statements
            if (tokens.is_token(TokenType::COMMA)) {
                stmts = arena.alloc<Line>(arena, tokens);
            }
            else if (tokens.is_token(TokenType::COLON)) {
                stmts = arena.alloc<Block>(arena, tokens);
            }
        }

        static std::vector<ElseIf*> parse_multiple(Arena& arena, Pipe<TokenData>& tokens) {
            std::vector<ElseIf*> elifs;
            while (tokens.is_token(TokenType::ELSE, 0) && tokens.is_token(TokenType::IF, 1)) {
                elifs.push_back(arena.alloc<ElseIf>(arena, tokens));
            }

            return elifs;
        }
    };
} // namespace gram