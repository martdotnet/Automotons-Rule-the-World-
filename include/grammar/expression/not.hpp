#pragma once
#include "expression.hpp"

namespace gram {
    struct ExpressionNot : Expression {
        Expression* expr;

        ExpressionNot(Arena& arena, Pipe<TokenData>& tokens)
            : Expression(OperatorOrder::PRIOR, tokens.peek_real_token()->pos) {
            // not
            tokens.consume_real_token();
            // parse expr prior
            expr = Expression::parse_prior(arena, tokens);
        }

        [[nodiscard]] static std::string tostring(ExpressionNot* expr) {
            return '!' + Expression::tostring(expr->expr);
        }
    };
} // namespace gram