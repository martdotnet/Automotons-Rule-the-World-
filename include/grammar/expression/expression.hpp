#pragma once
#include "arena.hpp"
#include "base.hpp"
#include "pipe.hpp"
#include "tokenizer/tokens.hpp"
#include <optional>

namespace gram {
    using namespace token;
    struct Expression {
        OperatorOrder order;
        Position pos;

        Expression(OperatorOrder order, Position file_pos) : order(order), pos(file_pos) {}
        Expression() = delete;
        virtual ~Expression() = default;

        static std::optional<OperatorType> get_operator(TokenType);

        static Expression* parse_prior(Arena&, Pipe<TokenData>&);
        static Expression* parse_variant(Arena&, Pipe<TokenData>&);

        [[nodiscard]] static std::string tostring(Expression*);
    };
} // namespace gram