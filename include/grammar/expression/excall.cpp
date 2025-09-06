#include "excall.hpp"
#include "base.hpp"

gram::ExpressionCall::ExpressionCall(Arena& arena, Pipe<TokenData>& tokens)
    : Expression(OperatorOrder::PRIOR) {
    // call
    tokens.consume();
    id = arena.alloc<Identifier>(arena, tokens);
    // ( args )
    tokens.assert_token(TokenType::PAREN_L, "'('");
    tokens.consume();
    if (tokens.is_token(TokenType::IDENTIFIER)) {
        args.push_back(arena.alloc<Identifier>(arena, tokens));
        while (tokens.is_token(TokenType::COMMA)) {
            tokens.consume();
            // must be arg
            args.push_back(arena.alloc<Identifier>(arena, tokens));
        }
    }
    tokens.assert_token(TokenType::PAREN_R, "'('");
    tokens.consume();
}