#pragma once
#include "contexts.hpp"
#include "position.hpp"
#include <vector>

namespace gram {
    using namespace token;
    struct Statement {
        Position pos;

        Statement(Position pos);
        Statement() = delete;

        virtual void parse(TokenContext&) = 0;
        virtual void semanticize(SemanticContext&) = 0;

        static Statement* parse_variant(TokenContext&, bool = true);
        static std::vector<Statement*> parse_multiple(TokenContext&);

        [[nodiscard]] virtual std::string tostring() = 0;
        [[nodiscard]] static std::string tostring(std::vector<Statement*>, bool = false);
    };
} // namespace gram