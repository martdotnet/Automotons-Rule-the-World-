#pragma once
#include "grammar/clause/blocks.hpp"
#include "grammar/clause/headerc.hpp"
#include "grammar/clause/headersimple.hpp"
#include "statement.hpp"
#include <variant>

namespace gram {
    struct StmtFor : Statement {
        std::variant<ForHeaderC*, ForHeaderSimple*> header;
        std::variant<Block*, Line*> stmts;

        StmtFor(TokenContext& ctx);

        void parse(TokenContext& ctx) override;
        void semanticize(SemanticContext& ctx) override;

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram