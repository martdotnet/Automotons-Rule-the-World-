#include "while.hpp"

gram::StmtWhile::StmtWhile(Arena& arena, Pipe<TokenData>& tokens) {
    // while
    tokens.consume_real_token();
    expr = Expression::parse_variant(arena, tokens);
    
    if (tokens.is_token(TokenType::COMMA)) {
        stmts = arena.alloc<Line>(arena, tokens);
    }
    else if (tokens.is_token(TokenType::COLON)) {
        stmts = arena.alloc<Block>(arena, tokens);
    }
}