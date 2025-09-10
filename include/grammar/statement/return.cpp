#include "return.hpp"

gram::StmtReturn::StmtReturn(Arena& arena, Pipe<TokenData>& tokens) {
    // return
    tokens.consume_real_token();
    if (!tokens.peek_real_token().has_value()) {
        return;
    }

    switch (tokens.peek_real_token().value().type) {
        case TokenType::IDENTIFIER:
        case TokenType::LITERAL_NUM:
        case TokenType::LITERAL_STRING:
        case TokenType::TRUE:
        case TokenType::FALSE:
        case TokenType::NOT:
        case TokenType::PAREN_L:
        case TokenType::PLUS:
        case TokenType::MINUS:
            expr = Expression::parse_variant(arena, tokens);
        default:
            return;
    }
}