#pragma once
#include "grammar/expression/expression.hpp"
#include "statement.hpp"
#include <string>

namespace gram {
    struct StmtReturn : Statement {
        Expression* expr;

        StmtReturn(TokenContext& ctx);

        void parse(TokenContext& ctx) override;
        void semanticize(SemanticContext& ctx) override;

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram