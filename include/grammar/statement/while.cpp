#include "while.hpp"

gram::StmtWhile::StmtWhile(Arena& arena, Pipe<TokenData>& tokens) {
    // while
    tokens.consume();
    expr = Expression::parse_variant(arena, tokens);
    tokens.assert_token(TokenType::COMMA, "','");
    tokens.consume();
    stmts = Statement::parse_multiple(arena, tokens);
}