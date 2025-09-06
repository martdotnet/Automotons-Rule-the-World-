#pragma once
#include <string>
#include "pipe.hpp"
#include "tokens.hpp"
#include "arena.hpp"

namespace gram {
    struct Grammar {
        virtual std::string assemble() = 0;
        virtual ~Grammar() = default;
    };
} // namespace gram