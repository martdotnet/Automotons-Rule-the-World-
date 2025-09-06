#include "inc.hpp"

gram::StmtInc::StmtInc(Arena& arena, Pipe<TokenData>& tokens) {
    // inc
    tokens.consume();
    id = arena.alloc<Identifier>(arena, tokens);
    if (tokens.is_token(TokenType::BY)) {
        tokens.consume();
        expr = Expression::parse_variant(arena, tokens);
    }
}