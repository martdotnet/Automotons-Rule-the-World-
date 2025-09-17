#pragma once
#include "base.hpp"
#include "expression.hpp"

namespace gram {
    struct Literal : Expression {
        LiteralType type;
        std::string value;

        Literal(TokenContext& ctx, LiteralType type);

        void parse(TokenContext& ctx) override;
        VarType resolve(SemanticContext& ctx) override;

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram