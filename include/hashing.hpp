#pragma once
#include "position.hpp"
#include "vartype.hpp"
#include <functional>
#include <vector>

namespace hashing {
    template <typename T> size_t hash_arr(const std::vector<T>& args) {
        size_t seed = 0;
        for (auto& arg : args) {
            combine_hash<T>(seed, arg);
        }
        return seed;
    }

    template <typename T, typename Hasher = std::hash<T>>
    void combine_hash(size_t& seed, const T& hashed) {
        size_t hash = Hasher()(hashed);
        // from 'boost' library
        constexpr auto G_RATIO = 0x9e3779b97f4a7c15;
        seed ^= hash + G_RATIO + (seed << 6) + (seed >> 2);
    }

    template <typename... Args> size_t hash(Args... args) {
        size_t seed = 0;
        (combine_hash(seed, args), ...);
        return seed;
    }

    template <typename... Hashing> struct TupleHashing {
        size_t operator()(const std::tuple<Hashing...>& h) const noexcept {
            size_t seed = 0;
            // very readable
            std::apply([&](const auto&... tupl) { seed = hashing::hash(tupl...); }, h);
            return seed;
        }
    };

    template <typename H, typename CustomHasher = std::hash<H>> struct VectorHashing {
        size_t operator()(const std::vector<H>& hs) const noexcept {
            size_t seed = 0;
            for (auto& h : hs) {
                combine_hash<H, CustomHasher>(seed, h);
            }
            return seed;
        }
    };

    struct PositionHasher {
        size_t operator()(const Position& pos) const noexcept {
            return hashing::hash(pos.line, pos.index);
        }
    };

    struct VarTypeHasher {
        size_t operator()(const VarType& type) const noexcept {
            return hashing::hash(type.kind, type.underlying_type);
        }
    };
} // namespace hashing