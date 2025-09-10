#pragma once
#include "../grammar.hpp"
#include "../statement/statement.hpp"
#include <string>

namespace gram {
    struct Block : Grammar {
        std::vector<Statement*> stmts;

        Block(Arena&, Pipe<TokenData>&);
        std::string assemble() override;
    };
    struct Line : Grammar {
        Statement* stmt;

        Line(Arena&, Pipe<TokenData>&);
        std::string assemble() override;
    };
} // namespace gram