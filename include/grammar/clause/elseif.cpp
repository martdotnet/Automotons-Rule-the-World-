#include "elseif.hpp"

gram::ElseIf::ElseIf(Arena& arena, Pipe<TokenData>& tokens) {
    // else if (already checked)
    tokens.consume_real_token();
    tokens.consume_real_token();
    // get expression
    expr = Expression::parse_variant(arena, tokens);
    // then statements
    if (tokens.is_token(TokenType::COMMA)) {
        stmts = arena.alloc<Line>(arena, tokens);
    }
    else if (tokens.is_token(TokenType::COLON)) {
        stmts = arena.alloc<Block>(arena, tokens);
    }
}

std::string gram::ElseIf::assemble() {
    throw std::runtime_error("Not implemented : ElseIf");
}

std::vector<gram::ElseIf*> gram::ElseIf::parse_multiple(Arena& arena, Pipe<TokenData>& tokens) {
    std::vector<ElseIf*> elifs;
    while (tokens.is_token(TokenType::ELSE, 0) && tokens.is_token(TokenType::IF, 1)) {
        elifs.push_back(arena.alloc<ElseIf>(arena, tokens));
    }

    return elifs;
}