#pragma once
#include <cstddef>
#include <format>

struct Position {
    size_t index;
    size_t line;

    Position(size_t line, size_t index) : index(index), line(line) {}

    bool operator==(const Position& other) const {
        return this->line == other.line && this->index == other.index;
    }
};

template <> struct std::formatter<Position> {
    constexpr auto parse(std::format_parse_context& ctx) {
        return ctx.begin();
    }

    auto format(const Position& pos, std::format_context& ctx) const {
        return format_to(ctx.out(), "{}:{}", pos.line, pos.index);
    }
};