#include "return.hpp"

gram::StmtReturn::StmtReturn(Arena& arena, Pipe<TokenData>& tokens) {
    // return
    tokens.consume();
    if (!tokens.peek().has_value()) {
        return;
    }

    switch (tokens.peek().value().type) {
        case TokenType::IDENTIFIER:
        case TokenType::LITERAL:
        case TokenType::NOT:
        case TokenType::PAREN_L:
        case TokenType::CALL:
            expr = Expression::parse_variant(arena, tokens);
        default:
            return;
    }
}