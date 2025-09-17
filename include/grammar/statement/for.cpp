#include "for.hpp"
#include "arena.hpp"
#include "grammar/clause/blocks.hpp"
#include "grammar/clause/headerc.hpp"
#include "grammar/clause/headersimple.hpp"
#include "pipe.hpp"
#include "semantics/table.hpp"
#include "statement.hpp"
#include <variant>

using namespace sem;

gram::StmtFor::StmtFor(TokenContext& ctx) : Statement(ctx.tokens.consume_real_token().pos) {
    parse(ctx);
}

void gram::StmtFor::parse(TokenContext& ctx) {
    bool paren = false;
    if (ctx.tokens.is_token(TokenType::PAREN_L)) {
        paren = true;
        ctx.tokens.consume_real_token();
    }
    // init
    std::variant<StmtInit*, StmtLet*> init;
    ctx.tokens.assert_has_token("an let or initialization clause in for header");
    auto init_token = ctx.tokens.peek_real_token().value();
    switch (init_token.type) {
        case TokenType::LET:
            init = ctx.arena.alloc<StmtLet>(ctx);
            break;
        case TokenType::IDENTIFIER:
            init = ctx.arena.alloc<StmtInit>(ctx);
            break;
        default:
            ctx.tokens.token_error("Expected an let or initialization clause in for header");
    }

    // header
    ctx.tokens.assert_has_token("a ';' or 'to' in for header");
    auto header_token = ctx.tokens.peek_real_token().value();
    switch (header_token.type) {
        case TokenType::SEMI:
            header = ctx.arena.alloc<ForHeaderC>(init, ctx);
            break;
        case TokenType::TO:
            header = ctx.arena.alloc<ForHeaderSimple>(init, ctx);
            break;
        default:
            ctx.tokens.token_error("Expected a ';' or 'to' in for header");
    }

    if (paren) {
        ctx.tokens.assert_token(TokenType::PAREN_R, "')' in for header");
        ctx.tokens.consume_real_token();
    }

    // stmts
    stmts = Block::parse_variant(ctx);
}
void gram::StmtFor::semanticize(SemanticContext& ctx) {
    struct {
        SemanticContext& ctx;
        void operator()(ForHeaderC*& c) {
            // do init statement
            std::visit([&](Statement* s) { return s->semanticize(ctx); }, c->init);
            // check if expr is boolean
            auto expr_type = c->expr->resolve(ctx);
            c->expr->assert_type(ctx, expr_type, VarType::BOOL);
            // do end statment
            std::visit([&](Statement* s) { return s->semanticize(ctx); }, c->end);
        }
        void operator()(ForHeaderSimple*& sim) {
            // do init
            std::visit([&](Statement* s) { return s->semanticize(ctx); }, sim->init);
            // assert to 'expr' to be a num
            auto expr_type = sim->expr->resolve(ctx);
            // TODO: allow implementation for expr_type to be 'string' if var is 'string'
            sim->expr->assert_type(ctx, expr_type, VarType::NUM);
        }
    } header_visitor{.ctx = ctx};

    // get current scope
    auto parent_scope = ctx.table.current();
    // allocate for loop scope
    auto block_scope = ctx.arena.alloc<BlockScope>(ScopeType::FOR, pos, parent_scope);
    // share scope to scope table
    ctx.table.declare(block_scope);
    ctx.table.enter_scope(block_scope);

    // do header after since header declares vars
    std::visit(header_visitor, header);
    Block::semanticize(ctx, stmts);
    ctx.table.exit_scope();
}

std::string gram::StmtFor::tostring() {
    struct {
        std::string operator()(ForHeaderC* c_header) {
            std::string header;
            header += std::visit([](Statement* val) { return val->tostring(); }, c_header->init) +
                      "; " + c_header->expr->tostring() + "; " +
                      std::visit([](Statement* val) { return val->tostring(); }, c_header->end);
            return header;
        }
        std::string operator()(ForHeaderSimple* simple_header) {
            std::string header;
            header +=
                std::visit([](Statement* val) { return val->tostring(); }, simple_header->init) +
                " to " + simple_header->expr->tostring();
            return header;
        }
    } for_visitor;

    return "for " + std::visit(for_visitor, header) + Block::tostring(stmts);
}