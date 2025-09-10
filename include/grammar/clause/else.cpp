#include "else.hpp"
#include "blocks.hpp"

gram::Else::Else(Arena& arena, Pipe<TokenData>& tokens) {
    // else (already checked)
    tokens.consume_real_token();
    if (tokens.is_token(TokenType::COMMA)) {
        stmts = arena.alloc<Line>(arena, tokens);
    }
    else if (tokens.is_token(TokenType::COLON)) {
        stmts = arena.alloc<Block>(arena, tokens);
    }
}

std::string gram::Else::assemble() {
    throw std::runtime_error("Not implemented : Else");
}