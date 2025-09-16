#pragma once
#include "statement.hpp"

namespace gram {
    struct StmtSkip : Statement {
        StmtSkip(Pipe<TokenData>& tokens) : Statement(tokens.consume_real_token().pos) {}
    };
} // namespace gram