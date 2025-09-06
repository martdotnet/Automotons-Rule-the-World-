#include "declare.hpp"

gram::VarDeclare::VarDeclare(Arena& arena, Pipe<TokenData>& tokens) {
    tokens.assert_token(TokenType::IDENTIFIER, "an indentifier");
    auto token = tokens.consume();
    name = token.value.value();
}

std::string gram::VarDeclare::assemble() {
    throw std::runtime_error("Not implemented : VarDeclare");
}