#include "foreach.hpp"

gram::StmtForeach::StmtForeach(Arena& arena, Pipe<TokenData>& tokens) {
    // foreach
    tokens.consume();

    bool paren = false;
    if (tokens.is_token(TokenType::PAREN_L)) {
        tokens.consume();
        paren = true;
    }
    
    tokens.assert_token(TokenType::LET, "'let'");
    tokens.consume();
    var = arena.alloc<VarDeclare>(arena, tokens);
    tokens.assert_token(TokenType::IN, "'in'");
    tokens.consume();
    id = arena.alloc<Identifier>(arena, tokens);

    if (paren) {
        tokens.assert_token(TokenType::PAREN_R, "')'");
        tokens.consume();
    }
    
    tokens.assert_token(TokenType::COMMA, "','");
    tokens.consume();
    stmts = Statement::parse_multiple(arena, tokens);
}