#pragma once
#include "../statement/statement.hpp"
#include <vector>

namespace gram {
    struct Else : Grammar {
        std::vector<Statement*> stmts;

        Else(Arena&, Pipe<TokenData>&);

        std::string assemble() override;
    };
} // namespace gram
