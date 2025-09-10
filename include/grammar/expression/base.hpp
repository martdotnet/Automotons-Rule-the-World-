#pragma once

namespace gram {
    enum class VarType {
        BOOL,
        NUM,
        STRING,
        ARRAY,
        DATA,
    };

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
        PRIOR,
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
} // namespace gram