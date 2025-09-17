#pragma once
#include "expression.hpp"

namespace gram {
    struct ExpressionOperation : Expression {
        Expression* left;
        OperatorType operation;
        Expression* right;

        ExpressionOperation(OperatorType operation, Expression* left, Expression* right,
                            Position pos);
        ExpressionOperation(TokenContext& ctx, Expression* left);

        void parse(TokenContext& ctx) override;
        VarType resolve(SemanticContext& ctx) override;

        static OperatorOrder get_operation_order(OperatorType op);

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram