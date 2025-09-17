#include "init.hpp"
#include "grammar/expression/expression.hpp"
#include "grammar/expression/identifier.hpp"
#include "semantics/sem_errors.hpp"
#include "semantics/table.hpp"
#include "statement.hpp"

using namespace sem;

gram::StmtInit::StmtInit(TokenContext& ctx) : Statement(ctx.tokens.peek_real_token()->pos) {
    parse(ctx);
}

void gram::StmtInit::parse(TokenContext& ctx) {
    id = ctx.arena.alloc<Identifier>(ctx);
    ctx.tokens.assert_token(TokenType::EQUALS, "'=' sign");
    ctx.tokens.consume_real_token();
    expr = Expression::parse_variant(ctx);
}

void gram::StmtInit::semanticize(SemanticContext& ctx) {
    // get scope
    auto& scope = ctx.table.current();

    // find var
    auto var = scope->find_variable(id->var->name);
    if (!var) {
        ctx.errors.error_undefined_id(id);
        return;
    }
    // get expression type
    auto res = expr->resolve(ctx);
    if (var->type == VarType::UNKNOWN) {
        // if decl is unknown, it is not initialized yet
        // so this init statement will share its type
        var->type = res;
    }
    else if (var->type != res) {
        ctx.errors.error_mismatch_id(id, var->type, res);
    }
}

std::string gram::StmtInit::tostring() {
    return id->tostring() + " = " + expr->tostring();
}