#include "while.hpp"
#include "grammar/clause/blocks.hpp"
#include "grammar/expression/expression.hpp"
#include "semantics/table.hpp"
#include "statement.hpp"
#include <variant>

using namespace sem;

gram::StmtWhile::StmtWhile(TokenContext& ctx) : Statement(ctx.tokens.consume_real_token().pos) {
    parse(ctx);
}

void gram::StmtWhile::parse(TokenContext& ctx) {
    expr = Expression::parse_variant(ctx);

    if (ctx.tokens.is_token(TokenType::COMMA)) {
        stmts = ctx.arena.alloc<Line>(ctx);
    }
    else if (ctx.tokens.is_token(TokenType::COLON)) {
        stmts = ctx.arena.alloc<Block>(ctx);
    }
}

void gram::StmtWhile::semanticize(SemanticContext& ctx) {
    // assert expr is boolean
    auto ex = expr->resolve(ctx);
    if (!expr->assert_type(ctx, ex, VarType::BOOL)) return;

    // do scope
    auto while_scope = ctx.arena.alloc<BlockScope>(ScopeType::WHILE, pos, ctx.table.current());
    ctx.table.enter_scope(while_scope);
    Block::semanticize(ctx, stmts);
    ctx.table.exit_scope();
}

std::string gram::StmtWhile::tostring() {
    return "while " + expr->tostring() + Block::tostring(stmts);
}