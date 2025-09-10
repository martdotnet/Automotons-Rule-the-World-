#include "let.hpp"

gram::StmtLet::StmtLet(Arena& arena, Pipe<TokenData>& tokens) : expr(nullptr) {
    // let
    tokens.consume_real_token();
    // id_name
    var = arena.alloc<VarDeclare>(arena, tokens);
    // = expr
    if (tokens.is_token(TokenType::EQUALS)) {
        tokens.consume_real_token();
        expr = Expression::parse_variant(arena, tokens);
    }
}