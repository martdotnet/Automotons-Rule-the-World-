#include "dec.hpp"
#include "grammar/expression/expression.hpp"
#include "grammar/expression/identifier.hpp"
#include "semantics/sem_errors.hpp"
#include "semantics/table.hpp"
#include "statement.hpp"

gram::StmtDec::StmtDec(TokenContext& ctx) : Statement(ctx.tokens.consume_real_token().pos) {
    parse(ctx);
}

void gram::StmtDec::parse(TokenContext& ctx) {
    id = ctx.arena.alloc<Identifier>(ctx);
    if (ctx.tokens.is_token(TokenType::BY)) {
        ctx.tokens.consume_real_token();
        expr = Expression::parse_variant(ctx);
    }
}

void gram::StmtDec::semanticize(SemanticContext& ctx) {
    /// literally the same as 'inc' just 'dec'
    auto& scope = ctx.table.current();
    // check var is declared
    auto var = scope->find_variable(id->var->name);
    if (!var) {
        ctx.errors.error_undefined_id(id);
        return;
    }

    // check if vartype is num, if not will give error
    if (var->type == VarType::UNKNOWN) {
        ctx.errors.error_unknown_expr(pos, VarType::NUM, var->type);
    }
    else if (var->type != VarType::NUM) {
        ctx.errors.error_mismatch_expr(pos, VarType::NUM, var->type);
    }

    // if we have an expression
    if (expr) {
        // check expr is num
        auto expr_type = expr->resolve(ctx);
        if (expr_type == VarType::NUM) return;
        // if not, invalid op
        ctx.errors.error_invalid_operation(pos, "dec", var->type);
    }
}

std::string gram::StmtDec::tostring() {
    std::string out = "dec " + id->tostring();
    if (expr) {
        out += " by " + expr->tostring();
    }
    return out;
}