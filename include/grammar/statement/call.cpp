#include "call.hpp"

gram::StmtCall::StmtCall(Arena& arena, Pipe<TokenData>& tokens) {
    // call
    tokens.consume_real_token();
    auto id = arena.alloc<Identifier>(arena, tokens);
    call = arena.alloc<ExpressionCall>(arena, tokens, id);
}