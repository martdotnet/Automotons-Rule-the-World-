#pragma once
#include "tokens.hpp"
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

    PipeBase(std::vector<T> buf, size_t index = 0) : buf(std::move(buf)), index(index) {}
};

template <typename T> class Pipe : public PipeBase<T> {
  public:
    Pipe(std::vector<T>& buf, size_t index = 0) : PipeBase<T>(buf, index) {}
    Pipe(const Pipe&) = delete;
    Pipe& operator=(const Pipe&) = delete;
};

template <> class Pipe<TokenData> : public PipeBase<TokenData> {
  public:
    Pipe(std::vector<TokenData> buf, size_t index = 0) : PipeBase<TokenData>(buf, index) {}
    Pipe(const Pipe&) = delete;
    Pipe& operator=(const Pipe&) = delete;

    // always peek before consume
    TokenData consume_real_token() {
        // must sure buf[index] != newline
        while (index < buf.size() && buf[index].type == TokenType::NEWLINE_CH) {
            index++;
        }
        // return token, inc index
        return buf[index++];
    }

    [[nodiscard]] std::optional<TokenData> peek_real_token(size_t offset = 0) {
        size_t extra = 0;
        while (index + extra < buf.size() && buf[index + extra].type == TokenType::NEWLINE_CH) {
            extra++;
        }

        if (index + offset + extra >= buf.size()) return {};
        return buf[index + offset + extra];
    }

    bool is_token(TokenType type, size_t offset = 0, bool real = true) {
        if (real) return (peek_real_token(offset).has_value() && peek_real_token(offset).value().type == type);
        return (peek(offset).has_value() && peek(offset).value().type == type);
    }

    bool assert_token(TokenType type, std::string&& msg, bool real = true) {
        auto peeked = real ? peek_real_token() : peek();
        if (assert_has_token(std::move(msg)) && peeked->type == type) {
            return true;
        }
        throw std::runtime_error(std::format("Expected {}, but received {} at {}:{}", msg,
                                             peeked->print_type(), peeked->line, peeked->index));
    }

    bool assert_has_token(std::string&& msg, bool real = true) {
        auto peeked = real ? peek_real_token() : peek();
        if (!peeked.has_value()) {
            throw std::runtime_error(std::format("Expected {}, but was at end of file", msg));
        }
        return true;
    }

    [[noreturn]] void token_error(std::string&& msg) {
        assert_has_token(std::move(msg));
        throw std::runtime_error(
            std::format("{} at line {}:{}.", msg, peek()->line, peek()->index));
    }
};

template <> class Pipe<std::string> {
  protected:
    std::string buf;
    size_t ix;

  public:
    size_t line;
    size_t index;

    Pipe(std::string buf) : buf(std::move(buf)), ix(0), line(1), index(0) {}
    Pipe(const Pipe&) = delete;
    Pipe& operator=(const Pipe&) = delete;

    // always peek before you consume
    char consume() {
        index++;
        if (buf[ix] == '\n') {
            line++;
            index = 0;
        }
        return buf[ix++];
    }

    [[nodiscard]] std::optional<char> peek(size_t offset = 0) {
        if (offset + ix >= buf.size()) {
            return {};
        }
        return buf[ix + offset];
    }

    bool is_char(char c, size_t offset = 0) {
        return (peek(offset).has_value() && c == peek(offset).value());
    }

    bool assert_has(std::string&& msg) {
        if (peek().has_value()) {
            return true;
        }
        throw std::runtime_error(
            std::format("Expected {}, but received EOF at line {}:{}", msg, line, index));
    }

    bool assert_is(char c, std::string&& msg) {
        if (assert_has(std::forward<std::string&&>(msg)) && peek().value() == c) {
            return true;
        }
        throw std::runtime_error(std::format("Expected {}, but received '{}' at line {}:{}", msg,
                                             peek().value(), line, index));
    }
};