#include "prior.hpp"
#include "base.hpp"

gram::ExpressionPrior::ExpressionPrior(Arena& arena, Pipe<TokenData>& tokens)
    : Expression(OperatorOrder::PRIOR) {
    // '('
    tokens.consume();
    // expr
    expr = Expression::parse_variant(arena, tokens);
    // next token ')'
    tokens.assert_token(TokenType::PAREN_R, "')'");
    tokens.consume();
}