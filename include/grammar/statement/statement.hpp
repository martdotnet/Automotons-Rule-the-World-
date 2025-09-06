#pragma once
#include "grammar/grammar.hpp"
#include <vector>

namespace gram {
    struct Statement : Grammar {
        virtual std::string assemble() override;

        virtual ~Statement() = default;

        static Statement* parse_variant(Arena& arena, Pipe<TokenData>& tokens);
        static std::vector<Statement*> parse_multiple(Arena& arena, Pipe<TokenData>& tokens);
    };
} // namespace gram