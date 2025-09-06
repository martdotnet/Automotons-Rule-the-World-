#pragma once
#include "../expression/expression.hpp"
#include "../statement/init.hpp"
#include "../statement/let.hpp"
#include <variant>

namespace gram {
    struct ForHeaderSimple : Grammar {
        std::variant<StmtInit*, StmtLet*> init;
        Expression* expr;

        ForHeaderSimple(std::variant<StmtInit*, StmtLet*>, Arena&, Pipe<TokenData>&);

        std::string assemble() override;
    };
} // namespace gram