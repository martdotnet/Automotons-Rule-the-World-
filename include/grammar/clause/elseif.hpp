#pragma once
#include "../expression/expression.hpp"
#include "../statement/statement.hpp"

namespace gram {
    struct ElseIf : Grammar {
        Expression* expr;
        std::vector<Statement*> stmts;

        ElseIf() = delete;
        ElseIf(Arena&, Pipe<TokenData>&);

        std::string assemble() override;

        static std::vector<ElseIf*> parse_multiple(Arena&, Pipe<TokenData>&);
    };
} // namespace gram