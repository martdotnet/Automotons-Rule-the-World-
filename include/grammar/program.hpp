#pragma once
#include "./statement/statement.hpp"

namespace gram {
    struct Program {
        std::vector<Statement*> stmts;

        Program(TokenContext& ctx) {
            stmts = Statement::parse_multiple(ctx);
        }
    };
} // namespace gram