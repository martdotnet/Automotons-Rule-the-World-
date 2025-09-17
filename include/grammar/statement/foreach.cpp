#include "foreach.hpp"
#include "grammar/clause/blocks.hpp"
#include "grammar/clause/declare.hpp"
#include "grammar/expression/identifier.hpp"
#include "semantics/sem_errors.hpp"
#include "semantics/table.hpp"
#include "statement.hpp"
#include <variant>

using namespace sem;

gram::StmtForeach::StmtForeach(TokenContext& ctx) : Statement(ctx.tokens.consume_real_token().pos) {
    parse(ctx);
}

void gram::StmtForeach::parse(TokenContext& ctx) {
    // optional parentheses
    bool paren = false;
    if (ctx.tokens.is_token(TokenType::PAREN_L)) {
        ctx.tokens.consume_real_token();
        paren = true;
    }

    ctx.tokens.assert_token(TokenType::LET, "'let'");
    ctx.tokens.consume_real_token();
    var = ctx.arena.alloc<VarDeclare>(ctx);
    ctx.tokens.assert_token(TokenType::IN, "'in'");
    ctx.tokens.consume_real_token();
    id = ctx.arena.alloc<Identifier>(ctx);

    if (paren) {
        ctx.tokens.assert_token(TokenType::PAREN_R, "')'");
        ctx.tokens.consume_real_token();
    }

    if (ctx.tokens.is_token(TokenType::COMMA)) {
        stmts = ctx.arena.alloc<Line>(ctx);
    }
    else if (ctx.tokens.is_token(TokenType::COLON)) {
        stmts = ctx.arena.alloc<Block>(ctx);
    }
}
void gram::StmtForeach::semanticize(SemanticContext& ctx) {
    // get current scope
    auto& scope = ctx.table.current();

    // check if list is a variable
    auto list_var = scope->find_variable(id->var->name);
    if (!list_var) {
        ctx.errors.error_undefined_id(id);
        return;
    }

    // get type of variable
    id->assert_type(ctx, list_var->type, VarType::ARRAY);

    // assert underlying type is something
    if (list_var->type.underlying_type == nullptr) {
        ctx.errors.error_undefined_id(id);
        return;
    }

    // we just started scope, so there is no previous iter var name
    auto block_scope = ctx.arena.alloc<BlockScope>(ScopeType::FOREACH, pos, scope);
    ctx.table.declare(block_scope);
    ctx.table.enter_scope(block_scope);

    // add var to symbol table
    auto var_info = ctx.arena.alloc<SymbolInfo>(var, *list_var->type.underlying_type);
    block_scope->declare_variable(var_info);

    // do statements
    Block::semanticize(ctx, stmts);
    // scope out
    ctx.table.exit_scope();
}

std::string gram::StmtForeach::tostring() {
    return "foreach let " + var->tostring() + " in " + id->tostring() + Block::tostring(stmts);
}