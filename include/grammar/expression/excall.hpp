#pragma once
#include "expression.hpp"
#include <vector>

namespace gram {
    struct Identifier;
    struct ExpressionCall : Expression {
        Identifier* id;
        std::vector<Expression*> args;

        ExpressionCall(TokenContext& ctx, Identifier* id);
        void parse(TokenContext& ctx) override;
        VarType resolve(SemanticContext& ctx) override;

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram