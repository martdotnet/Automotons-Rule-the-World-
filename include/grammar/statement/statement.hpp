#pragma once
#include "arena.hpp"
#include "pipe.hpp"
#include "tokenizer/tokens.hpp"
#include <vector>

namespace gram {
    using namespace token;
    struct Statement {
        Position pos;

        Statement(Position pos);
        virtual ~Statement() = default;

        static Statement* parse_variant(Arena&, Pipe<TokenData>&, bool = true);
        static std::vector<Statement*> parse_multiple(Arena&, Pipe<TokenData>&);

        [[nodiscard]] static std::string tostring(Statement*);
        [[nodiscard]] static std::string tostring(std::vector<Statement*>, bool = false);
    };
} // namespace gram