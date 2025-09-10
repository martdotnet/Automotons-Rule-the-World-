#pragma once
#include "./statement/statement.hpp"
#include "grammar.hpp"
#include <stdexcept>
#include <string>

namespace gram {
    struct Program : Grammar {
        std::vector<Statement*> stmts;

        Program(Arena& arena, Pipe<TokenData>& tokens) {
            stmts = Statement::parse_multiple(arena, tokens);
        }

        std::string assemble() override {
            throw std::runtime_error("Not implemented : Program");
        }
    };
} // namespace gram