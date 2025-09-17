#pragma once
#include "grammar/clause/declare.hpp"
#include "grammar/expression/expression.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtLet : Statement {
        VarDeclare* var;
        Expression* expr;

        StmtLet(TokenContext& ctx);

        void parse(TokenContext& ctx) override;
        void semanticize(SemanticContext& ctx) override;

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram