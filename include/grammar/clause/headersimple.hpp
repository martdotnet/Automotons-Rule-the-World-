#pragma once
#include "grammar/expression/expression.hpp"
#include "grammar/statement/init.hpp"
#include "grammar/statement/let.hpp"
#include <variant>

namespace gram {
    struct ForHeaderSimple {
        std::variant<StmtInit*, StmtLet*> init;
        Expression* expr;

        ForHeaderSimple(std::variant<StmtInit*, StmtLet*> init, Arena& arena,
                        Pipe<TokenData>& tokens)
            : init(init) {
            // to
            tokens.consume_real_token();
            // expr
            expr = Expression::parse_variant(arena, tokens);
        }
    };
} // namespace gram