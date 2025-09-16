#pragma once
#include "statement.hpp"

namespace gram {
    struct StmtBreak : Statement {
        StmtBreak(Pipe<token::TokenData>& tokens) : Statement(tokens.consume_real_token().pos) {}
    };
} // namespace gram