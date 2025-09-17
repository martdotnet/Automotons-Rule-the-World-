#pragma once
#include "grammar/expression/expression.hpp"
#include "grammar/statement/init.hpp"
#include "grammar/statement/let.hpp"
#include <variant>

namespace gram {
    struct ForHeaderSimple {
        std::variant<StmtInit*, StmtLet*> init;
        Expression* expr;

        ForHeaderSimple(std::variant<StmtInit*, StmtLet*> init, TokenContext& ctx) : init(init) {
            // to
            ctx.tokens.consume_real_token();
            // expr
            expr = Expression::parse_variant(ctx);
        }
    };
} // namespace gram