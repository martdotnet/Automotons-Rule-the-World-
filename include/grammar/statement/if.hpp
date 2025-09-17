#pragma once
#include "grammar/clause/else.hpp"
#include "grammar/clause/elseif.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtIf : Statement {
        Expression* expr;
        std::variant<Block*, Line*> stmts;
        std::vector<ElseIf*> elifs;
        Else* p_else;

        StmtIf(TokenContext& ctx);

        void parse(TokenContext& ctx) override;
        void semanticize(SemanticContext& ctx) override;

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram