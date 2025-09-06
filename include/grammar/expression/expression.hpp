#pragma once
#include "../grammar.hpp"
#include "base.hpp"
#include <optional>

namespace gram {
    struct Expression : Grammar {
        OperatorOrder order;

        Expression(OperatorOrder order) : order(order) {}
        Expression() = delete;

        static std::optional<OperatorType> get_operator(Pipe<TokenData>&);

        static Expression* parse_prior(Arena&, Pipe<TokenData>&);
        static Expression* parse_variant(Arena&, Pipe<TokenData>&);

        virtual std::string assemble() override;
    };
} // namespace gram