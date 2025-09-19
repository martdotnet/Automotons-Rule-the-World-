#pragma once
#include "position.hpp"
#include "tokenizer/tokens.hpp"
#include <cstddef>
#include <format>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

template <typename T> class PipeBase {
  protected:
    std::vector<T> buf;
    size_t index;

  public:
    [[nodiscard]] virtual std::optional<T> peek(size_t offset = 0) {
        if (offset + index >= buf.size()) {
            return {};
        }
        return buf[index + offset];
    }
    // always peek before consume
    virtual T consume() {
        return buf[index++];
    }

    PipeBase(std::vector<T>& buf, size_t index = 0) : buf(std::move(buf)), index(index) {}
};

template <typename T> class Pipe : public PipeBase<T> {
  public:
    Pipe(std::vector<T>& buf, size_t index = 0) : PipeBase<T>(buf, index) {}
    Pipe(const Pipe&) = delete;
    Pipe& operator=(const Pipe&) = delete;
};

template <> class Pipe<token::TokenData> : public PipeBase<token::TokenData> {
  public:
    Pipe(std::vector<token::TokenData>& buf, size_t index = 0)
        : PipeBase<token::TokenData>(buf, index) {}
    Pipe(const Pipe&) = delete;
    Pipe& operator=(const Pipe&) = delete;

    // always peek before consume
    bool is_token(token::TokenType type, size_t offset = 0) {
        return (peek(offset).has_value() && peek(offset).value().type == type);
    }

    bool assert_token(token::TokenType type, std::string&& msg) {
        auto peeked = peek();
        if (assert_has_token(std::move(msg)) && peeked->type == type) {
            return true;
        }
        throw std::runtime_error(std::format("Expected {}, but received {} at {}", msg,
                                             peeked->print_type(), peeked->pos));
    }

    bool assert_has_token(std::string&& msg) {
        if (!peek().has_value()) {
            throw std::runtime_error(std::format("Expected {}, but was at end of file", msg));
        }
        return true;
    }

    [[noreturn]] void token_error(std::string&& msg) {
        assert_has_token(std::move(msg));
        throw std::runtime_error(std::format("{} at line {}.", msg, peek()->pos));
    }
};

template <> class Pipe<std::string> {
  protected:
    std::string buf;
    size_t ix;
    std::vector<size_t> line_indexes;
    size_t line_index;

  public:
    Pipe(std::string buf, size_t lines = 100)
        : buf(buf), ix(0), line_index(0), line_indexes(lines) {}
    Pipe(const Pipe&) = delete;
    Pipe& operator=(const Pipe&) = delete;

    // always peek before you consume
    char consume() {
        line_indexes[line_index]++;
        if (buf[ix] == '\n') {
            line_index++;
            if (line_index >= line_indexes.size()) {
                // start new line
                line_indexes.push_back(0);
            }
        }
        return buf[ix++];
    }

    [[nodiscard]] std::optional<char> peek(size_t offset = 0) {
        if (offset + ix >= buf.size()) {
            return {};
        }
        return buf[ix + offset];
    }

    // peek but multiple
    [[nodiscard]] std::optional<std::string_view> span(size_t length) {
        if (ix + length > buf.length()) {
            return {};
        }
        return std::string_view(buf).substr(ix, length);
    }

    bool is_char(char c, size_t offset = 0) {
        return (peek(offset).has_value() && c == peek(offset).value());
    }

    bool assert_has(std::string&& msg) {
        if (peek().has_value()) {
            return true;
        }
        throw std::runtime_error(std::format("Expected {}, but received EOF at line {}:{}", msg,
                                             line_index + 1, line_indexes[line_index]));
    }

    bool assert_is(char c, std::string&& msg) {
        if (assert_has(std::forward<std::string&&>(msg)) && peek().value() == c) {
            return true;
        }
        throw std::runtime_error(std::format("Expected {}, but received '{}' at line {}:{}", msg,
                                             peek().value(), line_index + 1,
                                             line_indexes[line_index]));
    }

    Position find_prev_pos(int back = 0) {
        // total line_indexes + line_index = file
        // reach line_indexes[line_index] = 0
        // + 1
        Position current = Position(line_index, line_indexes[line_index]);
        while (back != 0) {
            int takeaway = (current.index < back ? current.index : back);
            current.index -= takeaway;
            back -= takeaway;
            if (back != 0 && current.index == 0) {
                current.line--;
                current.index = line_indexes[current.line];
            }
        }
        // offset by one; line and index starts at one
        current.line++;
        current.index++;
        return current;
    }
};