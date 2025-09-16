#pragma once
#include "expression.hpp"

namespace gram {
    using namespace token;
    struct ExpressionPrior : Expression {
        Expression* expr;

        ExpressionPrior(Arena& arena, Pipe<TokenData>& tokens)
            : Expression(OperatorOrder::PRIOR, tokens.peek_real_token()->pos) {
            // '('
            tokens.consume_real_token();
            // expr
            expr = Expression::parse_variant(arena, tokens);
            // next token ')'
            tokens.assert_token(TokenType::PAREN_R, "')'");
            tokens.consume_real_token();
        }

        [[nodiscard]] static std::string tostring(ExpressionPrior* prior) {
            std::string out;
            out += '(' + Expression::tostring(prior->expr) + ')';
            return out;
        }
    };
} // namespace gram