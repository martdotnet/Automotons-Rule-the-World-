#include "foreach.hpp"

gram::StmtForeach::StmtForeach(Arena& arena, Pipe<TokenData>& tokens) {
    // foreach
    tokens.consume_real_token();

    bool paren = false;
    if (tokens.is_token(TokenType::PAREN_L)) {
        tokens.consume_real_token();
        paren = true;
    }
    
    tokens.assert_token(TokenType::LET, "'let'");
    tokens.consume_real_token();
    var = arena.alloc<VarDeclare>(arena, tokens);
    tokens.assert_token(TokenType::IN, "'in'");
    tokens.consume_real_token();
    id = arena.alloc<Identifier>(arena, tokens);

    if (paren) {
        tokens.assert_token(TokenType::PAREN_R, "')'");
        tokens.consume_real_token();
    }
    
    if (tokens.is_token(TokenType::COMMA)) {
        stmts = arena.alloc<Line>(arena, tokens);
    }
    else if (tokens.is_token(TokenType::COLON)) {
        stmts = arena.alloc<Block>(arena, tokens);
    }
}