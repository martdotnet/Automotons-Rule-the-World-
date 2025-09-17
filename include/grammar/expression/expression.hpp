#pragma once
#include "base.hpp"
#include "contexts.hpp"
#include "tokenizer/tokens.hpp"
#include "vartype.hpp"
#include <optional>

namespace gram {
    using namespace token;
    struct Expression {
        OperatorOrder order;
        Position pos;

        Expression(OperatorOrder order, Position file_pos) : order(order), pos(file_pos) {}
        Expression() = delete;

        virtual void parse(TokenContext&) = 0;
        virtual VarType resolve(SemanticContext&) = 0;

        bool assert_type(SemanticContext&, VarType&, VarType);

        static std::optional<OperatorType> get_operator(TokenType);

        static Expression* parse_prior(TokenContext&);
        static Expression* parse_variant(TokenContext&);

        [[nodiscard]] virtual std::string tostring() = 0;
    };
} // namespace gram