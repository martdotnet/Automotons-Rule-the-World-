#include "call.hpp"
#include "arena.hpp"
#include "grammar/expression/excall.hpp"
#include "grammar/expression/identifier.hpp"
#include "pipe.hpp"

gram::StmtCall::StmtCall(TokenContext& ctx) : Statement(ctx.tokens.consume_real_token().pos) {
    parse(ctx);
}

void gram::StmtCall::parse(TokenContext& ctx) {
    auto id = ctx.arena.alloc<Identifier>(ctx);
    call = ctx.arena.alloc<ExpressionCall>(ctx, id);
}

void gram::StmtCall::semanticize(SemanticContext& ctx) {
    // don't need type
    call->resolve(ctx);
}

std::string gram::StmtCall::tostring() {
    return "call " + call->tostring();
}