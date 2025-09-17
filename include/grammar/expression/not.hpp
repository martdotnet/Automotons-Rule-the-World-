#pragma once
#include "expression.hpp"

namespace gram {
    struct ExpressionNot : Expression {
        Expression* expr;

        ExpressionNot(TokenContext& ctx);

        void parse(TokenContext& ctx) override;
        VarType resolve(SemanticContext& ctx) override;

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram