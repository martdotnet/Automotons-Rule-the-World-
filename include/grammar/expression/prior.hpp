#pragma once
#include "expression.hpp"

namespace gram {
    using namespace token;
    struct ExpressionPrior : Expression {
        Expression* expr;

        ExpressionPrior(TokenContext& ctx);

        void parse(TokenContext& ctx) override;
        VarType resolve(SemanticContext& ctx) override;

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram