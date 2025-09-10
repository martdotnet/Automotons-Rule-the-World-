#pragma once
#include "../expression/excall.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtCall : Statement {
        ExpressionCall* call;

        StmtCall(Arena& arena, Pipe<TokenData>& tokens);
    };
} // namespace gram