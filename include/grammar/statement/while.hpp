#pragma once
#include "grammar/clause/blocks.hpp"
#include "grammar/expression/expression.hpp"
#include "statement.hpp"
#include <variant>

namespace gram {
    struct StmtWhile : Statement {
        Expression* expr;
        std::variant<Block*, Line*> stmts;

        StmtWhile(TokenContext& ctx);

        void parse(TokenContext& ctx) override;
        void semanticize(SemanticContext& ctx) override;

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram