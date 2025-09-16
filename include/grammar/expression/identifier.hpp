#pragma once
#include "expression.hpp"
#include "grammar/clause/declare.hpp"
#include <vector>

namespace gram {
    struct Identifier : Expression {
        // first is this
        VarDeclare* var;
        // then get array index element (optional)
        std::vector<Expression*> array_tails;
        // then do member (optional)
        Identifier* member;
        // so we get
        // declared_var[2 + id][something_num].member_variable
        // as valid and represented by ExpressionIdentifier

        Identifier(Arena& arena, Pipe<TokenData>& tokens)
            : Expression(OperatorOrder::PRIOR, tokens.peek_real_token()->pos), array_tails(),
              member(nullptr) {
            // parses identifier
            var = arena.alloc<VarDeclare>(arena, tokens);
            // parse array_tails
            while (tokens.is_token(TokenType::BRACK_L)) {
                tokens.consume_real_token();
                array_tails.push_back(Expression::parse_variant(arena, tokens));
                tokens.assert_token(TokenType::BRACK_R, "']' to end array indexer");
                tokens.consume_real_token();
            }
            // parse member
            if (tokens.is_token(TokenType::PERIOD)) {
                tokens.consume_real_token();
                member = arena.alloc<Identifier>(arena, tokens);
            }
        }

        [[nodiscard]] static std::string tostring(Identifier* id) {
            std::string out = "";
            out += VarDeclare::tostring(id->var);
            for (auto tail : id->array_tails) {
                out += '[' + Expression::tostring(tail) + ']';
            }

            if (id->member) {
                out += '.' + Identifier::tostring(id->member);
            }
            return out;
        }
    };
} // namespace gram