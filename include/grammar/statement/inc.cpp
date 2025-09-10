#include "inc.hpp"

gram::StmtInc::StmtInc(Arena& arena, Pipe<TokenData>& tokens) {
    // inc
    tokens.consume_real_token();
    id = arena.alloc<Identifier>(arena, tokens);
    if (tokens.is_token(TokenType::BY)) {
        tokens.consume_real_token();
        expr = Expression::parse_variant(arena, tokens);
    }
}