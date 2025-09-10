#include "blocks.hpp"

gram::Block::Block(Arena& arena, Pipe<TokenData>& tokens) {
    // :
    tokens.consume_real_token();
    // if we have 'if [expr]: ::'
    // this is valid
    if (!tokens.is_token(TokenType::END)) {
        // the false doesn't call peek_real_token() but peek()
        tokens.assert_token(TokenType::NEWLINE_CH, "a newline after ':'", false);
    }

    stmts = Statement::parse_multiple(arena, tokens);
}

std::string gram::Block::assemble() {
    throw std::runtime_error("Not implemented : VarDeclare");
}

gram::Line::Line(Arena& arena, Pipe<TokenData>& tokens) {
    // ,
    tokens.consume_real_token();
    stmt = Statement::parse_variant(arena, tokens, false); // so we don't consume newlines twice
}

std::string gram::Line::assemble() {
    throw std::runtime_error("Not implemented : VarDeclare");
}