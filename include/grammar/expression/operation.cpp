#include "operation.hpp"
#include "expression.hpp"
#include "semantics/sem_errors.hpp"
#include <stdexcept>

gram::ExpressionOperation::ExpressionOperation(OperatorType operation, Expression* left,
                                               Expression* right, Position pos)
    : Expression(get_operation_order(operation), pos), operation(operation), left(left),
      right(right) {}

// not used
gram::ExpressionOperation::ExpressionOperation(TokenContext& ctx, Expression* left)
    : Expression((OperatorOrder)0, Position(0, 0)), left(left) {
    parse(ctx);
}

void gram::ExpressionOperation::parse(TokenContext& ctx) {
    throw std::runtime_error("parse() of ExpressionOperation should never be called. Use "
                             "Expression::parse_variant() instead.");
}
VarType gram::ExpressionOperation::resolve(SemanticContext& ctx) {
    VarType res_left = left->resolve(ctx);
    VarType res_right = right->resolve(ctx);

    switch (order) {
        case OperatorOrder::OR:
        case OperatorOrder::AND:
            assert_type(ctx, res_left, VarType::BOOL);
            assert_type(ctx, res_right, VarType::BOOL);
            return VarType::BOOL;

        case OperatorOrder::COMP:
            // ensure types match
            assert_type(ctx, res_left, res_right);
            // resolves to a boolean
            return VarType::BOOL;

        case OperatorOrder::ADDITIVE:
            switch (res_left.kind) {
                // valid types with + and - operations
                case VarType::NUM:
                case VarType::STRING:
                case VarType::ARRAY:
                    assert_type(ctx, res_left, res_right);
                    return res_left;
                // invalid op
                default:
                    ctx.errors.error_invalid_operation(pos, op_tostring(operation), res_left,
                                                       res_right);
                    return VarType::UNKNOWN;
            }
            break;
        case OperatorOrder::MULTIPLICATIVE:
            switch (res_left.kind) {
                case VarType::NUM:
                    assert_type(ctx, res_right, VarType::NUM);
                    return VarType::NUM;
                default:
                    ctx.errors.error_invalid_operation(pos, op_tostring(operation), res_left,
                                                       res_right);
                    return VarType::UNKNOWN;
            }
            break;
        // should not ever go to the cases below
        case gram::OperatorOrder::PRIOR:
        case gram::OperatorOrder::COUNT:
            return VarType::UNKNOWN;
    }
    return VarType::UNKNOWN;
}

gram::OperatorOrder gram::ExpressionOperation::get_operation_order(OperatorType op) {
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

std::string gram::ExpressionOperation::tostring() {
    return '{' + left->tostring() + ' ' + op_tostring(operation) + ' ' + right->tostring() + '}';
}