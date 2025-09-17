#include "let.hpp"
#include "grammar/clause/declare.hpp"
#include "grammar/expression/expression.hpp"
#include "semantics/sem_errors.hpp"
#include "semantics/table.hpp"
#include "statement.hpp"

using namespace sem;

gram::StmtLet::StmtLet(TokenContext& ctx)
    : Statement(ctx.tokens.consume_real_token().pos), expr(nullptr) {
    parse(ctx);
}

void gram::StmtLet::parse(TokenContext& ctx) {
    // id_name
    var = ctx.arena.alloc<VarDeclare>(ctx);
    // = expr
    if (ctx.tokens.is_token(TokenType::EQUALS)) {
        ctx.tokens.consume_real_token();
        expr = Expression::parse_variant(ctx);
    }
}

void gram::StmtLet::semanticize(SemanticContext& ctx) {
    // get scope
    auto& scope = ctx.table.current();
    // make symbol info
    auto info = ctx.arena.alloc<SymbolInfo>(var);
    // parse expr type if there
    if (expr != nullptr) {
        auto expr_type = expr->resolve(ctx);
        info->type = expr_type;
    }
    // declare var
    auto var = scope->declare_variable(info);
    // if we get a nullptr
    if (!var) {
        // record error
        auto declared = scope->find_variable(info->var->name);
        ctx.errors.error_duplicate_var(declared, info->var);
    }
}

std::string gram::StmtLet::tostring() {
    std::string out = "let " + var->tostring();
    if (expr) {
        out += " = " + expr->tostring();
    }
    return out;
}