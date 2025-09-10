#pragma once
#include "blocks.hpp"
#include <variant>

namespace gram {
    struct Else : Grammar {
        std::variant<Block*, Line*> stmts;

        Else(Arena&, Pipe<TokenData>&);

        std::string assemble() override;
    };
} // namespace gram
