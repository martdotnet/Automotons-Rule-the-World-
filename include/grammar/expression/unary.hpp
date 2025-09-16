#pragma once
#include "expression.hpp"

namespace gram {
    struct ExpressionUnary : Expression {
        // + or -
        OperatorType op;
        Expression* expr;

        ExpressionUnary(Arena& arena, Pipe<TokenData>& tokens)
            : Expression(OperatorOrder::PRIOR, tokens.peek_real_token()->pos) {
            // '+' or '-'
            op = Expression::get_operator(tokens.consume_real_token().type).value();
            // expr (should be prior : unary, !, (), lit, id, func())
            expr = Expression::parse_prior(arena, tokens);
        }

        [[nodiscard]] static std::string tostring(ExpressionUnary* unary) {
            std::string out;
            out += "(" + op_tostring(unary->op) + Expression::tostring(unary->expr) + ")";
            return out;
        }
    };
} // namespace gram