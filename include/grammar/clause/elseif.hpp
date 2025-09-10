#pragma once
#include "../expression/expression.hpp"
#include "../clause/blocks.hpp"
#include <variant>

namespace gram {
    struct ElseIf : Grammar {
        Expression* expr;
        std::variant<Block*, Line*> stmts;

        ElseIf() = delete;
        ElseIf(Arena&, Pipe<TokenData>&);

        std::string assemble() override;

        static std::vector<ElseIf*> parse_multiple(Arena&, Pipe<TokenData>&);
    };
} // namespace gram