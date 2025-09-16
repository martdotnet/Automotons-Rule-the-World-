#pragma once
#include "grammar/clause/declare.hpp"
#include "grammar/expression/expression.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtLet : Statement {
        VarDeclare* var;
        Expression* expr;

        StmtLet(Arena& arena, Pipe<TokenData>& tokens)
            : Statement(tokens.consume_real_token().pos), expr(nullptr) {
            // id_name
            var = arena.alloc<VarDeclare>(arena, tokens);
            // = expr
            if (tokens.is_token(TokenType::EQUALS)) {
                tokens.consume_real_token();
                expr = Expression::parse_variant(arena, tokens);
            }
        }
        [[nodiscard]] static std::string tostring(StmtLet* let) {
            std::string out;
            out += "let " + VarDeclare::tostring(let->var);

            if (let->expr) {
                out += " = " + Expression::tostring(let->expr);
            }

            return out;
        }
    };
} // namespace gram