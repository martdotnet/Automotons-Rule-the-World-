#include "define.hpp"

gram::StmtDefine::StmtDefine(Arena& arena, Pipe<TokenData>& tokens) : params(), stmts() {
    // define
    tokens.consume();
    var = arena.alloc<VarDeclare>(arena, tokens);
    // ( params )
    tokens.assert_token(TokenType::PAREN_L, "'('");
    tokens.consume();
    if (tokens.is_token(TokenType::IDENTIFIER)) {
        params.push_back(arena.alloc<VarDeclare>(arena, tokens));
        while (tokens.is_token(TokenType::COMMA)) {
            tokens.consume();
            // must be param
            params.push_back(arena.alloc<VarDeclare>(arena, tokens));
        }
    }
    tokens.assert_token(TokenType::PAREN_R, "'('");
    tokens.consume();

    // stmts
    stmts = Statement::parse_multiple(arena, tokens);
}