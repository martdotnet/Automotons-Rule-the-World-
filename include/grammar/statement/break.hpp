#pragma once
#include "statement.hpp"
#include <stdexcept>

namespace gram {
    struct StmtBreak : Statement {
        std::string assemble() override {
            throw std::runtime_error("Not implemented : Skip");
        }
    };
}