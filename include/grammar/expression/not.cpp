#include "not.hpp"
#include "pipe.hpp"

gram::ExpressionNot::ExpressionNot(TokenContext& ctx)
    : Expression(OperatorOrder::PRIOR, ctx.tokens.peek_real_token()->pos) {
    parse(ctx);
}

void gram::ExpressionNot::parse(TokenContext& ctx) {
    // not
    ctx.tokens.consume_real_token();
    // parse expr prior
    expr = Expression::parse_prior(ctx);
}

VarType gram::ExpressionNot::resolve(SemanticContext& ctx) {
    auto expr_type = expr->resolve(ctx);
    expr->assert_type(ctx, expr_type, VarType::BOOL);
    // even if the expr returns an error, we know they wanted a boolean there
    return VarType::BOOL;
}

std::string gram::ExpressionNot::tostring() {
    return '!' + expr->tostring();
}