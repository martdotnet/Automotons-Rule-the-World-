#include "else.hpp"

gram::Else::Else(Arena& arena, Pipe<TokenData>& tokens) {
    // else (already checked)
    tokens.consume();
    // look for comma
    tokens.assert_token(TokenType::COMMA, "','");
    tokens.consume();
    // then statements
    stmts = Statement::parse_multiple(arena, tokens);
}

std::string gram::Else::assemble() {
    throw std::runtime_error("Not implemented : Else");
}