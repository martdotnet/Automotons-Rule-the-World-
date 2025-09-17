#include "unary.hpp"
#include "expression.hpp"
#include "pipe.hpp"
#include "semantics/sem_errors.hpp"

gram::ExpressionUnary::ExpressionUnary(TokenContext& ctx)
    : Expression(OperatorOrder::PRIOR, ctx.tokens.peek_real_token()->pos) {
    parse(ctx);
}

void gram::ExpressionUnary::parse(TokenContext& ctx) {
    // '+' or '-'
    op = Expression::get_operator(ctx.tokens.consume_real_token().type).value();
    // expr (should be prior : unary, !, (), lit, id, func())
    expr = Expression::parse_prior(ctx);
}

VarType gram::ExpressionUnary::resolve(SemanticContext& ctx) {
    auto unary_expr_type = expr->resolve(ctx);
    switch (unary_expr_type.kind) {
        case VarType::NUM:
            return VarType::NUM;
        default:
            ctx.errors.error_invalid_operation(expr->pos, op_tostring(op), unary_expr_type);
            return VarType::UNKNOWN;
    }
}

std::string gram::ExpressionUnary::tostring() {
    return '(' + op_tostring(op) + expr->tostring() + ')';
}