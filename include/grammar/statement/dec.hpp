#pragma once
#include "grammar/expression/expression.hpp"
#include "grammar/expression/identifier.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtDec : Statement {
        Identifier* id;
        Expression* expr;

        StmtDec(Arena& arena, Pipe<TokenData>& tokens)
            : Statement(tokens.consume_real_token().pos) {
            id = arena.alloc<Identifier>(arena, tokens);
            if (tokens.is_token(TokenType::BY)) {
                tokens.consume_real_token();
                expr = Expression::parse_variant(arena, tokens);
            }
        }

        [[nodiscard]] static std::string tostring(StmtDec* dec) {
            std::string out = "";
            out += "dec " + Identifier::tostring(dec->id);
            if (dec->expr) {
                out += " by " + Expression::tostring(dec->expr);
            }
            return out;
        }
    };
} // namespace gram