#include "unary.hpp"
#include "base.hpp"

gram::ExpressionUnary::ExpressionUnary(Arena& arena, Pipe<TokenData>& tokens)
    : Expression(OperatorOrder::PRIOR) {
    // '+' or '-'
    op = Expression::get_operator(tokens.consume_real_token().type).value();
    // expr (should be prior : unary, !, (), lit, id, func())
    expr = Expression::parse_prior(arena, tokens);
}