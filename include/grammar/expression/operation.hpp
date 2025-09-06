#pragma once
#include "expression.hpp"

namespace gram {
    struct ExpressionOperation : Expression {
        Expression* left;
        OperatorType operation;
        Expression* right;

        inline ExpressionOperation(OperatorType operation, Expression* left, Expression* right)
            : Expression(get_operation_order(operation)), operation(operation), left(left),
              right(right) {}

        inline static OperatorOrder get_operation_order(OperatorType op) {
            if (op == OperatorType::OR) {
                return OperatorOrder::OR;
            }
            else if (op == OperatorType::AND) {
                return OperatorOrder::AND;
            }
            else if (op == OperatorType::NOT) {
                return OperatorOrder::NOT;
            }
            else if (op >= OperatorType::IF_EQ && op <= OperatorType::IF_LTEQ) {
                return OperatorOrder::COMP;
            }
            else if (op == OperatorType::ADD || op == OperatorType::SUB) {
                return OperatorOrder::ADDITIVE;
            }
            else if (op == OperatorType::PRIOR) {
                return OperatorOrder::PRIOR;
            }
            else {
                return OperatorOrder::MULTIPLICATIVE;
            }
        }
    };
} // namespace gram