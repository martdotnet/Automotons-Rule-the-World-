#include "if.hpp"

gram::StmtIf::StmtIf(Arena& arena, Pipe<TokenData>& tokens) {
    // if
    tokens.consume();
    // expr
    expr = Expression::parse_variant(arena, tokens);
    // comma
    tokens.assert_token(TokenType::COMMA, "','");
    tokens.consume();
    // statements
    stmts = Statement::parse_multiple(arena, tokens);

    elifs = ElseIf::parse_multiple(arena, tokens);
    if (tokens.is_token(TokenType::ELSE)) {
        p_else = arena.alloc<Else>(arena, tokens);
    }
    else {
        p_else = nullptr;
    }
}