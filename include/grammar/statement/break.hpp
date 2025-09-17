#pragma once
#include "statement.hpp"

namespace gram {
    struct StmtBreak : Statement {
        StmtBreak(TokenContext& ctx);

        void parse(TokenContext& ctx) override;
        void semanticize(SemanticContext& ctx) override;

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram