#pragma once
#include "grammar/clause/blocks.hpp"
#include "grammar/expression/expression.hpp"
#include "statement.hpp"
#include <variant>

namespace gram {
    struct StmtWhile : Statement {
        Expression* expr;
        std::variant<Block*, Line*> stmts;

        StmtWhile(Arena& arena, Pipe<TokenData>& tokens)
            : Statement(tokens.consume_real_token().pos) {
            expr = Expression::parse_variant(arena, tokens);

            if (tokens.is_token(TokenType::COMMA)) {
                stmts = arena.alloc<Line>(arena, tokens);
            }
            else if (tokens.is_token(TokenType::COLON)) {
                stmts = arena.alloc<Block>(arena, tokens);
            }
        }

        [[nodiscard]] static std::string tostring(StmtWhile* stmt_while) {
            BlockLineVisitor visitor;
            std::string out;
            out += "while " + Expression::tostring(stmt_while->expr) +
                   std::visit(visitor, stmt_while->stmts);
            return out;
        }
    };
} // namespace gram