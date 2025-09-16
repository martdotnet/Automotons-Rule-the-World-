#pragma once
#include "grammar/expression/excall.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtCall : Statement {
        ExpressionCall* call;

        StmtCall(Arena& arena, Pipe<TokenData>& tokens)
            : Statement(tokens.consume_real_token().pos) {
            auto id = arena.alloc<Identifier>(arena, tokens);
            call = arena.alloc<ExpressionCall>(arena, tokens, id);
        }

        [[nodiscard]] static std::string tostring(StmtCall* call) {
            return "call " + Expression::tostring(call->call);
        }
    };
} // namespace gram