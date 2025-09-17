#pragma once
#include "grammar/expression/excall.hpp"
#include "statement.hpp"

namespace gram {
    struct StmtCall : Statement {
        ExpressionCall* call;

        StmtCall(TokenContext& ctx);

        void parse(TokenContext& ctx) override;
        void semanticize(SemanticContext& ctx) override;

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram