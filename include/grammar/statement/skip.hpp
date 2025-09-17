#pragma once
#include "statement.hpp"

namespace gram {
    struct StmtSkip : Statement {
        StmtSkip(TokenContext& tokens);

        void parse(TokenContext& ctx) override;
        void semanticize(SemanticContext& ctx) override;

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram