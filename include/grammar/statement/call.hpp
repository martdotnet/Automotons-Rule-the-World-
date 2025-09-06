#pragma once
#include "../expression/identifier.hpp"
#include "statement.hpp"
#include <vector>

namespace gram {
    struct StmtCall : Statement {
        Identifier* id;
        std::vector<Identifier*> args;

        StmtCall(Arena& arena, Pipe<TokenData>& tokens);
    };
} // namespace gram