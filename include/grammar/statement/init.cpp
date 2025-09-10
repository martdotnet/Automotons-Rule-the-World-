#include "init.hpp"

gram::StmtInit::StmtInit(Arena& arena, Pipe<TokenData>& tokens) {
    id = arena.alloc<Identifier>(arena, tokens);
    tokens.assert_token(TokenType::EQUALS, "'=' sign");
    tokens.consume_real_token();
    expr = Expression::parse_variant(arena, tokens);
}