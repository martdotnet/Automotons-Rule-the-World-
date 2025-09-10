#include "define.hpp"

gram::StmtDefine::StmtDefine(Arena& arena, Pipe<TokenData>& tokens) : params(), stmts() {
    // define
    tokens.consume_real_token();
    var = arena.alloc<VarDeclare>(arena, tokens);
    // ( params )
    tokens.assert_token(TokenType::PAREN_L, "'('");
    tokens.consume_real_token();
    if (tokens.is_token(TokenType::IDENTIFIER)) {
        params.push_back(arena.alloc<VarDeclare>(arena, tokens));
        while (tokens.is_token(TokenType::COMMA)) {
            tokens.consume_real_token();
            // must be param
            params.push_back(arena.alloc<VarDeclare>(arena, tokens));
        }
    }
    tokens.assert_token(TokenType::PAREN_R, "'('");
    tokens.consume_real_token();

    // stmts
    if (tokens.is_token(TokenType::COMMA)) {
        stmts = arena.alloc<Line>(arena, tokens);
    }
    else if (tokens.is_token(TokenType::COLON)) {
        stmts = arena.alloc<Block>(arena, tokens);
    }
}