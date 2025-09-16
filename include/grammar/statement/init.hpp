#pragma once
#include "grammar/expression/expression.hpp"
#include "grammar/expression/identifier.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtInit : Statement {
        Identifier* id;
        Expression* expr;

        StmtInit(Arena& arena, Pipe<TokenData>& tokens) : Statement(tokens.peek_real_token()->pos) {
            id = arena.alloc<Identifier>(arena, tokens);
            tokens.assert_token(TokenType::EQUALS, "'=' sign");
            tokens.consume_real_token();
            expr = Expression::parse_variant(arena, tokens);
        }
        [[nodiscard]] static std::string tostring(StmtInit* init) {
            std::string out;
            out += Identifier::tostring(init->id) + " = " + Expression::tostring(init->expr);
            return out;
        }
    };
} // namespace gram