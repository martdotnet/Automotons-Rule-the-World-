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

        // no newline check
        static Statement* parse_bare_variant(TokenContext&);
        // newline check
        static Statement* parse_variant(TokenContext&);
        static std::vector<Statement*> parse_multiple(TokenContext&);

        [[nodiscard]] virtual std::string tostring() = 0;
        [[nodiscard]] static std::string tostring(std::vector<Statement*>, bool = false);
    };
} // namespace gram