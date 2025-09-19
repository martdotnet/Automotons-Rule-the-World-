#include "prior.hpp"
#include "expression.hpp"
#include "pipe.hpp"

gram::ExpressionPrior::ExpressionPrior(TokenContext& ctx)
    : Expression(OperatorOrder::PRIOR, ctx.tokens.peek()->pos) {
    parse(ctx);
}

void gram::ExpressionPrior::parse(TokenContext& ctx) {
    // '('
    ctx.tokens.consume();
    // expr
    expr = Expression::parse_variant(ctx);
    // next token ')'
    ctx.tokens.assert_token(TokenType::PAREN_R, "')'");
    ctx.tokens.consume();
}

VarType gram::ExpressionPrior::resolve(SemanticContext& ctx) {
    return expr->resolve(ctx);
}

std::string gram::ExpressionPrior::tostring() {
    return '(' + expr->tostring() + ')';
}