#pragma once
#include "grammar/expression/expression.hpp"
#include "grammar/expression/identifier.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtInit : Statement {
        Identifier* id;
        Expression* expr;

        StmtInit(TokenContext& ctx);

        void parse(TokenContext& ctx) override;
        void semanticize(SemanticContext& ctx) override;

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram