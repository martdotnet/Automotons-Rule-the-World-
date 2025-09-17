#pragma once
#include "expression.hpp"

namespace gram {
    struct ExpressionUnary : Expression {
        // + or -
        OperatorType op;
        Expression* expr;

        ExpressionUnary(TokenContext& ctx);
        void parse(TokenContext& ctx) override;
        VarType resolve(SemanticContext& ctx) override;

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram