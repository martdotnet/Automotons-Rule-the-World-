#pragma once
#include "grammar/clause/blocks.hpp"
#include "grammar/clause/declare.hpp"
#include "statement.hpp"
#include <variant>
#include <vector>

namespace gram {
    struct StmtDefine : Statement {
        VarDeclare* var;
        std::vector<VarDeclare*> params;
        std::variant<Block*, Line*> stmts;

        StmtDefine(TokenContext& ctx);

        void parse(TokenContext& ctx) override;
        void semanticize(SemanticContext& ctx) override;

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram