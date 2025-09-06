#pragma once
#include "tokens.hpp"
#include <cstddef>
#include <format>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

template <typename T> class PipeBase {
  protected:
    std::vector<T> buf;
    size_t index;

  public:
    [[nodiscard]] inline virtual std::optional<T> peek(size_t offset = 0) {
        if (offset + index >= buf.size()) {
            return {};
        }
        return buf[index + offset];
    }
    inline virtual T consume() {
        return buf[index++];
    }

    PipeBase(std::vector<T> buf, size_t index = 0) : buf(std::move(buf)), index(index) {}
};

template <typename T> class Pipe : public PipeBase<T> {
  public:
    Pipe(std::vector<T> buf, size_t index = 0) : PipeBase<T>(buf, index) {}
};

template <> class Pipe<TokenData> : public PipeBase<TokenData> {
  public:
    Pipe(std::vector<TokenData> buf, size_t index = 0) : PipeBase<TokenData>(buf, index) {}

    // will act as consume but deletes next tokens if they match
    // inline TokenData consume(TokenType token = TokenType::NEWLINE_CH) {
    //     auto rtn = PipeBase::consume();
    //     while (is_token(token)) {
    //         consume();
    //     }
    //     return rtn;
    // }

    bool is_token(TokenType type, size_t offset = 0) {
        return (peek(offset).has_value() && peek(offset).value().type == type);
    }

    bool assert_token(TokenType type, std::string&& msg) {
        auto peeked = peek();
        if (assert_has_token(std::move(msg)) && peeked->type == type) {
            return true;
        }
        throw std::runtime_error(std::format("Expected {}, but received {} at {}:{}", msg,
                                             peeked->print_type(), peeked->line, peeked->index));
    }

    bool assert_has_token(std::string&& msg) {
        if (!peek().has_value()) {
            throw std::runtime_error(std::format("Expected {}, but was at end of file -> at {}:{}",
                                                 msg, peek(-1).has_value() ? peek(-1)->line : 0,
                                                 peek(-1).has_value() ? peek(-1)->index : 0));
        }
        return true;
    }

    [[noreturn]] void token_error(std::string&& msg) {
        assert_has_token(std::move(msg));
        throw std::runtime_error(
            std::format("{} at line {}:{}.", msg, peek()->line, peek()->index));
    }
};