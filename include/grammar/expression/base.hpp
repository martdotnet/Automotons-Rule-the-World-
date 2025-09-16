#pragma once
#include <format>
#include <stdexcept>
#include <string>

namespace gram {
    enum class OperatorType {
        OR,
        AND,
        NOT,
        IF_EQ,
        IF_NEQ,
        IF_GT,
        IF_LT,
        IF_GTEQ,
        IF_LTEQ,
        ADD,
        SUB,
        MULT,
        DIV,
        MOD,
        PRIOR
    };

    enum class OperatorOrder : int {
        OR,
        AND,
        COMP,
        ADDITIVE,
        MULTIPLICATIVE,
        PRIOR,
        // array sizing
        COUNT,
    };

    inline std::string op_tostring(OperatorType type) {
        switch (type) {
            case OperatorType::OR:
                return "||";
            case OperatorType::AND:
                return "&&";
            case OperatorType::NOT:
                return "!";
            case OperatorType::IF_EQ:
                return "==";
            case OperatorType::IF_NEQ:
                return "!=";
            case OperatorType::IF_GT:
                return ">";
            case OperatorType::IF_LT:
                return "<";
            case OperatorType::IF_GTEQ:
                return ">=";
            case OperatorType::IF_LTEQ:
                return "<=";
            case OperatorType::ADD:
                return "+";
            case OperatorType::SUB:
                return "-";
            case OperatorType::MULT:
                return "*";
            case OperatorType::DIV:
                return "/";
            case OperatorType::MOD:
                return "%";
            case OperatorType::PRIOR:
                return "()";
        }
        throw std::invalid_argument(
            std::format("Given OperatorType value {} is out of bounds", (int)type));
    }

    enum class LiteralType {
        UNKNOWN,
        BOOL,
        NUMBER,
        STRING,
        NONE,
    };
} // namespace gram