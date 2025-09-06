#include "let.hpp"

gram::StmtLet::StmtLet(Arena& arena, Pipe<TokenData>& tokens) {
    // let
    tokens.consume();
    // id_name
    var = arena.alloc<VarDeclare>(arena, tokens);
    // = expr
    if (tokens.is_token(TokenType::EQUALS)) {
        tokens.consume();
        expr = Expression::parse_variant(arena, tokens);
    }
    else {
        expr = nullptr;
    }
}