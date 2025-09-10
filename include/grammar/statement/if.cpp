#include "if.hpp"

gram::StmtIf::StmtIf(Arena& arena, Pipe<TokenData>& tokens) : p_else(nullptr) {
    // if
    tokens.consume_real_token();
    // expr
    expr = Expression::parse_variant(arena, tokens);
    // statements
    if (tokens.is_token(TokenType::COMMA)) {
        stmts = arena.alloc<Line>(arena, tokens);
    }
    else if (tokens.is_token(TokenType::COLON)) {
        stmts = arena.alloc<Block>(arena, tokens);
    }

    elifs = ElseIf::parse_multiple(arena, tokens);
    if (tokens.is_token(TokenType::ELSE)) {
        p_else = arena.alloc<Else>(arena, tokens);
    }
}