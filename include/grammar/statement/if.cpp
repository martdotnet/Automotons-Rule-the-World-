#include "if.hpp"
#include "grammar/clause/else.hpp"
#include "grammar/clause/elseif.hpp"
#include "semantics/table.hpp"
#include "statement.hpp"

using namespace sem;

gram::StmtIf::StmtIf(TokenContext& ctx)
    : Statement(ctx.tokens.consume_real_token().pos), p_else(nullptr) {
    parse(ctx);
}

void gram::StmtIf::parse(TokenContext& ctx) {
    // expr
    expr = Expression::parse_variant(ctx);
    // statements
    if (ctx.tokens.is_token(TokenType::COMMA)) {
        stmts = ctx.arena.alloc<Line>(ctx);
    }
    else if (ctx.tokens.is_token(TokenType::COLON)) {
        stmts = ctx.arena.alloc<Block>(ctx);
    }

    elifs = ElseIf::parse_multiple(ctx);
    if (ctx.tokens.is_token(TokenType::ELSE)) {
        p_else = ctx.arena.alloc<Else>(ctx);
    }
}
void gram::StmtIf::semanticize(SemanticContext& ctx) {
    auto& scope = ctx.table.current();
    // check expr is boolean
    auto res = expr->resolve(ctx);
    expr->assert_type(ctx, res, VarType::BOOL);
    // alloc scope and define
    auto if_scope = ctx.arena.alloc<BlockScope>(ScopeType::IF, pos, scope);
    ctx.table.declare(if_scope);
    // do scope statements
    ctx.table.enter_scope(if_scope);
    Block::semanticize(ctx, stmts);
    ctx.table.exit_scope();

    // else ifs
    for (auto& elif : elifs) {
        // same as 'if'
        // check expr is boolean
        auto res = elif->expr->resolve(ctx);
        elif->expr->assert_type(ctx, res, VarType::BOOL);
        // alloc scope and define
        auto elif_scope = ctx.arena.alloc<BlockScope>(ScopeType::IF, elif->pos, scope);
        ctx.table.declare(elif_scope);
        // do scope statements
        ctx.table.enter_scope(elif_scope);
        Block::semanticize(ctx, elif->stmts);
        ctx.table.exit_scope();
    }
    // else
    if (p_else) {
        // same minus expr check
        // alloc scope and define
        auto else_scope = ctx.arena.alloc<BlockScope>(ScopeType::IF, p_else->pos, scope);
        ctx.table.declare(else_scope);
        // do scope statements
        ctx.table.enter_scope(else_scope);
        Block::semanticize(ctx, p_else->stmts);
        ctx.table.exit_scope();
    }
}

std::string gram::StmtIf::tostring() {
    // if expr,
    std::string out = "if " + expr->tostring() + Block::tostring(stmts);
    if (elifs.size() > 0) {
        for (int i = 0; i < elifs.size(); i++) {
            // else if expr,
            out += "else if " + elifs[i]->expr->tostring() + Block::tostring(elifs[i]->stmts);
        }
    }
    if (p_else) {
        out += "else" + Block::tostring(p_else->stmts);
    }
    return out;
}