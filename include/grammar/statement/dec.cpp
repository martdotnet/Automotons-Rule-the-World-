#include "dec.hpp"

gram::StmtDec::StmtDec(Arena& arena, Pipe<TokenData>& tokens) {
    // dec
    tokens.consume();
    id = arena.alloc<Identifier>(arena, tokens);
    if (tokens.is_token(TokenType::BY)) {
        tokens.consume();
        expr = Expression::parse_variant(arena, tokens);
    }
}