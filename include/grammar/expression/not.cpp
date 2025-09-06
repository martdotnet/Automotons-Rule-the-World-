#include "not.hpp"

gram::ExpressionNot::ExpressionNot(Arena& arena, Pipe<TokenData>& tokens)
    : Expression(OperatorOrder::NOT) {
    // not
    tokens.consume();
    // parse either another not, (), identifier, or literal
    expr = Expression::parse_prior(arena, tokens);
}