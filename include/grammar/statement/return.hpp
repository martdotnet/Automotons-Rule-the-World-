#pragma once
#include "grammar/expression/expression.hpp"
#include "statement.hpp"
#include <string>

namespace gram {
    struct StmtReturn : Statement {
        Expression* expr;

        StmtReturn(Arena& arena, Pipe<TokenData>& tokens)
            : Statement(tokens.consume_real_token().pos) {
            if (!tokens.peek_real_token().has_value()) {
                return;
            }

            switch (tokens.peek_real_token().value().type) {
                case TokenType::IDENTIFIER:
                case TokenType::LITERAL_NUM:
                case TokenType::LITERAL_STRING:
                case TokenType::TRUE:
                case TokenType::FALSE:
                case TokenType::NOT:
                case TokenType::PAREN_L:
                case TokenType::PLUS:
                case TokenType::MINUS:
                    expr = Expression::parse_variant(arena, tokens);
                default:
                    return;
            }
        }

        [[nodiscard]] static std::string tostring(StmtReturn* stmt_return) {
            std::string out;
            out += "return";
            if (stmt_return->expr) {
                out += " " + Expression::tostring(stmt_return->expr);
            }
            return out;
        }
    };
} // namespace gram