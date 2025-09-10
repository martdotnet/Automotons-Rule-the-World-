#include "identifier.hpp"
#include "base.hpp"

gram::Identifier::Identifier(Arena& arena, Pipe<TokenData>& tokens)
    : Expression(OperatorOrder::PRIOR), array_tails(), member(nullptr) {
    // parses VarDeclare
    decl = arena.alloc<VarDeclare>(arena, tokens);
    // parse array_tails
    while (tokens.is_token(TokenType::BRACK_L)) {
        tokens.consume_real_token();
        array_tails.push_back(Expression::parse_variant(arena, tokens));
        tokens.assert_token(TokenType::BRACK_R, "']' to end array indexer");
        tokens.consume_real_token();
    }
    // parse member
    if (tokens.is_token(TokenType::PERIOD)) {
        tokens.consume_real_token();
        member = arena.alloc<Identifier>(arena, tokens);
    }
}
