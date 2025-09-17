#pragma once
#include "grammar/expression/expression.hpp"
#include "grammar/expression/identifier.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtDec : Statement {
        Identifier* id;
        Expression* expr;

        StmtDec(TokenContext& ctx);

        void parse(TokenContext& ctx) override;
        void semanticize(SemanticContext& ctx) override;

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram