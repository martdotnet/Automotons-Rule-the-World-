#include "elseif.hpp"

gram::ElseIf::ElseIf(Arena& arena, Pipe<TokenData>& tokens) {
    // else if (already checked)
    tokens.consume();
    tokens.consume();
    // get expression
    expr = Expression::parse_variant(arena, tokens);
    // look for comma
    tokens.assert_token(TokenType::COMMA, "','");
    tokens.consume();
    // then statements
    stmts = Statement::parse_multiple(arena, tokens);
    // end is handled by parse_multiple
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