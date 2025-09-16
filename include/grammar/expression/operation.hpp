#pragma once
#include "expression.hpp"
#include <sstream>

namespace gram {
    struct ExpressionOperation : Expression {
        Expression* left;
        OperatorType operation;
        Expression* right;

        ExpressionOperation(OperatorType operation, Expression* left, Expression* right,
                            Position pos)
            : Expression(get_operation_order(operation), pos), operation(operation), left(left),
              right(right) {}

        static OperatorOrder get_operation_order(OperatorType op) {
            if (op == OperatorType::OR) {
                return OperatorOrder::OR;
            }
            else if (op == OperatorType::AND) {
                return OperatorOrder::AND;
            }
            else if (op == OperatorType::NOT) {
                return OperatorOrder::PRIOR;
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

        [[nodiscard]] static std::string tostring(ExpressionOperation* oper) {
            std::ostringstream out;

            out << "{" << Expression::tostring(oper->left) << " " << op_tostring(oper->operation)
                << " " << Expression::tostring(oper->right) << "}";
            return out.str();
        }
    };
} // namespace gram