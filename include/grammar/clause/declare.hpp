#pragma once
#include "../grammar.hpp"
#include <string>

namespace gram {
    struct VarDeclare : Grammar {
        std::string name;

        VarDeclare(Arena&, Pipe<TokenData>&);
        std::string assemble() override;
    };
} // namespace gram