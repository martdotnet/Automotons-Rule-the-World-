#include "excall.hpp"
#include "base.hpp"

gram::ExpressionCall::ExpressionCall(Arena& arena, Pipe<TokenData>& tokens, Identifier* id)
    : Expression(OperatorOrder::PRIOR), id(id) {
    // ( args )
    tokens.assert_token(TokenType::PAREN_L, "'('");
    tokens.consume_real_token();
    tokens.assert_has_token("Expected closing ) for arguments list");
    switch (tokens.peek_real_token().value().type) {
        case TokenType::IDENTIFIER:
        case TokenType::LITERAL_NUM:
        case TokenType::LITERAL_STRING:
        case TokenType::TRUE:
        case TokenType::FALSE:
        case TokenType::NOT:
        case TokenType::PAREN_L:
        case TokenType::PLUS:
        case TokenType::MINUS:
            args.push_back(Expression::parse_variant(arena, tokens));
            while (tokens.is_token(TokenType::COMMA)) {
                tokens.consume_real_token();
                // must be arg
                args.push_back(Expression::parse_variant(arena, tokens));
            }
            break;
        default: break;
    }
    tokens.assert_token(TokenType::PAREN_R, "')'");
    tokens.consume_real_token();
}