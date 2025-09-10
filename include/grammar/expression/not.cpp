#include "not.hpp"

gram::ExpressionNot::ExpressionNot(Arena& arena, Pipe<TokenData>& tokens)
    : Expression(OperatorOrder::PRIOR) {
    // not
    tokens.consume_real_token();
    // parse expr prior
    expr = Expression::parse_prior(arena, tokens);
}