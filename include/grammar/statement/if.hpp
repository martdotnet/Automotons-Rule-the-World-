#pragma once
#include "grammar/clause/else.hpp"
#include "grammar/clause/elseif.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtIf : Statement {
        Expression* expr;
        std::variant<Block*, Line*> stmts;
        std::vector<ElseIf*> elifs;
        Else* p_else;

        StmtIf(Arena& arena, Pipe<TokenData>& tokens)
            : Statement(tokens.consume_real_token().pos), p_else(nullptr) {
            // expr
            expr = Expression::parse_variant(arena, tokens);
            // statements
            if (tokens.is_token(TokenType::COMMA)) {
                stmts = arena.alloc<Line>(arena, tokens);
            }
            else if (tokens.is_token(TokenType::COLON)) {
                stmts = arena.alloc<Block>(arena, tokens);
            }

            elifs = ElseIf::parse_multiple(arena, tokens);
            if (tokens.is_token(TokenType::ELSE)) {
                p_else = arena.alloc<Else>(arena, tokens);
            }
        }

        [[nodiscard]] static std::string tostring(StmtIf* stmt_if) {
            std::string out;
            BlockLineVisitor visitor;
            // if expr,
            out +=
                "if " + Expression::tostring(stmt_if->expr) + std::visit(visitor, stmt_if->stmts);
            if (stmt_if->elifs.size() > 0) {
                for (int i = 0; i < stmt_if->elifs.size(); i++) {
                    // else if expr,
                    out += "else if " +
                           Expression::tostring(stmt_if->elifs[i]->expr)
                           // stmts*
                           + std::visit(visitor, stmt_if->elifs[i]->stmts);
                }
            }
            if (stmt_if->p_else) {
                out += "else" + std::visit(visitor, stmt_if->p_else->stmts);
            }
            return out;
        }
    };
} // namespace gram