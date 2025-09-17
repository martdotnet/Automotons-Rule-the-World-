#pragma once
#include "grammar/clause/blocks.hpp"
#include "grammar/clause/declare.hpp"
#include "grammar/expression/identifier.hpp"
#include "statement.hpp"
#include <variant>

namespace gram {
    struct StmtForeach : Statement {
        VarDeclare* var;
        Identifier* id;
        std::variant<Block*, Line*> stmts;

        StmtForeach(TokenContext& ctx);

        void parse(TokenContext& ctx) override;
        void semanticize(SemanticContext& ctx) override;

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram