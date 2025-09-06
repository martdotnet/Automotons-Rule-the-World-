#pragma once
#include "../expression/expression.hpp"
#include "../statement/dec.hpp"
#include "../statement/inc.hpp"
#include "../statement/init.hpp"
#include "../statement/let.hpp"
#include <variant>

namespace gram {
    struct ForHeaderC : Grammar {
        std::variant<StmtInit*, StmtLet*> init;
        Expression* expr;
        std::variant<StmtInit*, StmtInc*, StmtDec*> end;

        ForHeaderC(std::variant<StmtInit*, StmtLet*> init, Arena& arena, Pipe<TokenData>& tokens);
        std::string assemble() override;
    };
} // namespace gram