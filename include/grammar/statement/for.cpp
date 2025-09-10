#include "for.hpp"

gram::StmtFor::StmtFor(Arena& arena, Pipe<TokenData>& tokens) {
    // for
    tokens.consume_real_token();
    bool paren = false;
    if (tokens.is_token(TokenType::PAREN_L)) {
        paren = true;
        tokens.consume_real_token();
    }
    // init
    std::variant<StmtInit*, StmtLet*> init;
    tokens.assert_has_token("an let or initialization clause in for header");
    auto init_token = tokens.peek_real_token().value();
    switch (init_token.type) {
        case TokenType::LET:
            init = arena.alloc<StmtLet>(arena, tokens);
            break;
        case TokenType::IDENTIFIER:
            init = arena.alloc<StmtInit>(arena, tokens);
            break;
        default:
            tokens.token_error("Expected an let or initialization clause in for header");
    }

    // header
    tokens.assert_has_token("a ';' or 'to' in for header");
    auto header_token = tokens.peek_real_token().value();
    switch (header_token.type) {
        case TokenType::SEMI:
            header = arena.alloc<ForHeaderC>(init, arena, tokens);
            break;
        case TokenType::TO:
            header = arena.alloc<ForHeaderSimple>(init, arena, tokens);
            break;
        default:
            tokens.token_error("Expected a ';' or 'to' in for header");
    }

    if (paren) {
        tokens.assert_token(TokenType::PAREN_R, "')' in for header");
        tokens.consume_real_token();
    }

    // stmts
    if (tokens.is_token(TokenType::COMMA)) {
        stmts = arena.alloc<Line>(arena, tokens);
    }
    else if (tokens.is_token(TokenType::COLON)) {
        stmts = arena.alloc<Block>(arena, tokens);
    }
}