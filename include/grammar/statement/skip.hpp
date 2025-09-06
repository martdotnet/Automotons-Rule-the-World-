#pragma once
#include "statement.hpp"
#include <stdexcept>

namespace gram {
    struct StmtSkip : Statement {
        std::string assemble() override {
            throw std::runtime_error("Not implemented : Skip");
        }
    };
}