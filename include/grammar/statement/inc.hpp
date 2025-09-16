#pragma once
#include "grammar/expression/expression.hpp"
#include "grammar/expression/identifier.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtInc : Statement {
        Identifier* id;
        Expression* expr;

        StmtInc(Arena& arena, Pipe<TokenData>& tokens)
            : Statement(tokens.consume_real_token().pos) {
            id = arena.alloc<Identifier>(arena, tokens);
            if (tokens.is_token(TokenType::BY)) {
                tokens.consume_real_token();
                expr = Expression::parse_variant(arena, tokens);
            }
        }

        [[nodiscard]] static std::string tostring(StmtInc* inc) {
            std::string out;
            out += "inc " + Identifier::tostring(inc->id);
            if (inc->expr) {
                out += " by " + Expression::tostring(inc->expr);
            }
            return out;
        }
    };
} // namespace gram