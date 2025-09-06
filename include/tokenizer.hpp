#pragma once
#include <format>
#include <fstream>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

#include "./tokens.hpp"
#include "tokens.hpp"

class Tokenizer {
  private:
    std::string contents_;
    size_t buf_ix_;
    size_t cur_line_ = 1;
    size_t line_index_ = 0;

    char consume() {
        line_index_++;
        return contents_[buf_ix_++];
    }
    [[nodiscard]] std::optional<char> peek(size_t offset = 0) {
        if (offset + buf_ix_ < contents_.length()) {
            return contents_[offset + buf_ix_];
        }
        return {};
    }

    [[nodiscard]] bool allowed_disrupts(char c) {
        // all characters that can disrupt variable names, keywords, and literals,
        switch (c) {
            case ' ':
            case '\t':
            case '\n':
            case '%':
            case '&':
            case '(':
            case ')':
            case '*':
            case '+':
            case ',':
            case '-':
            case '.':
            case '/':
            case ';':
            case '<':
            case '=':
            case '>':
            case '[':
            case ']':
            case '|':
            case '~':
                return true;
            default:
                return false;
        }
    }

  public:
    inline Tokenizer(std::string contents)
        : contents_(std::move(contents)), buf_ix_(0), line_index_(0), cur_line_(1) {}
    inline Tokenizer(const char* path) : buf_ix_(0) {
        std::fstream file(path, std::ios::in);
        std::stringstream stream;
        stream << file.rdbuf();
        contents_ = stream.str();
        file.close();
    }

    inline std::vector<TokenData> parse_buf() {
        std::vector<TokenData> tokens;

        while (peek().has_value()) {
            std::string partition = "";
            auto peeked = peek();

            // used to determine varNames and literals
            bool ignore_var = false;
            bool ignore_literal_num = false;
            bool ignore_literal_str = false;

            // check if var candidate
            if (peek().has_value() && !isalpha(peek().value()) && peek().value() != '_') {
                ignore_var = true;
            }
            // get word
            while (peek().has_value() && !allowed_disrupts(peek().value())) {
                char c = consume();
                // see if breaks qualifications for var or literal
                if (!ignore_var && !isalnum(c) && c != '_') {
                    ignore_var = true;
                }
                if (!ignore_literal_num && !isdigit(c)) {
                    ignore_literal_num = true;
                }

                partition.push_back(c);
            }

            // check if word matches keywords
            if (partition == "if") {
                TokenData token(TokenType::IF, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "else") {
                TokenData token(TokenType::ELSE, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "for") {
                TokenData token(TokenType::FOR, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "foreach") {
                TokenData token(TokenType::FOREACH, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "to") {
                TokenData token(TokenType::TO, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "in") {
                TokenData token(TokenType::IN, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "while") {
                TokenData token(TokenType::WHILE, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "define") {
                TokenData token(TokenType::DEFINE, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "call") {
                TokenData token(TokenType::CALL, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "end") {
                TokenData token(TokenType::END, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "break") {
                TokenData token(TokenType::BREAK, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "skip") {
                TokenData token(TokenType::SKIP, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "return") {
                TokenData token(TokenType::RETURN, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "let") {
                TokenData token(TokenType::LET, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "inc" || partition == "INC") {
                TokenData token(TokenType::INC, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "dec" || partition == "DEC") {
                TokenData token(TokenType::DEC, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "by" || partition == "BY") {
                TokenData token(TokenType::BY, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "or" || partition == "OR") {
                TokenData token(TokenType::OR, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "and" || partition == "AND") {
                TokenData token(TokenType::AND, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (partition == "not" || partition == "NOT") {
                TokenData token(TokenType::NOT, {}, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (!ignore_var) {
                TokenData token(TokenType::IDENTIFIER, partition, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else if (!ignore_literal_num || !ignore_literal_str) {
                TokenData token(TokenType::LITERAL, partition, cur_line_, line_index_);
                tokens.push_back(token);
            }
            else {
                // gibberish was sent out
                throw std::runtime_error(
                    format("Unknown token {} at line {}:{}", partition, cur_line_, line_index_));
            }

            // we parsed a word and was interrupted
            // figure out the interrupt
            while (peek().has_value() && !isalnum(peek().value())) {
                char c = consume();
                TokenData token((TokenType)0, {}, cur_line_, line_index_);
                switch (c) {
                    case ' ':
                    case '\t':
                        continue;
                    case '\n':
                        cur_line_++;
                        line_index_ = 0;
                        // match indexers
                        token.type = TokenType::NEWLINE_CH;
                        break;
                    case ';':
                        token.type = TokenType::SEMI;
                        break;
                    case ',':
                        token.type = TokenType::COMMA;
                        break;
                    case '[':
                        token.type = TokenType::BRACK_L;
                        break;
                    case ']':
                        token.type = TokenType::BRACK_R;
                        break;
                    case '.':
                        token.type = TokenType::PERIOD;
                        break;
                    case '=':
                        // check if equals
                        if (peek().has_value() && peek().value() == '=') {
                            // is ==
                            consume();
                            token.type = TokenType::IF_EQ;
                            break;
                        }
                        token.type = TokenType::EQUALS;
                        break;
                    case '|':
                        // look for ||
                        if (peek().has_value() && peek().value() == '|') {
                            // is ||
                            consume();
                            token.type = TokenType::OR;
                            break;
                        }
                        // otherwise error occured
                        else {
                            throw std::runtime_error(
                                std::format("Expected || at line {}:{}", cur_line_, line_index_));
                        }
                    case '&':
                        // look for &&
                        if (peek().has_value() && peek().value() == '&') {
                            // is &&
                            consume();
                            token.type = TokenType::AND;
                            break;
                        }
                        // otherwise error occured
                        else {
                            throw std::runtime_error(
                                std::format("Expected && at line {}:{}", cur_line_, line_index_));
                        }
                    case '!':
                        // look for !=
                        if (peek().has_value() && peek().value() == '=') {
                            // is !=
                            consume();
                            token.type = TokenType::IF_NEQ;
                            break;
                        }
                        token.type = TokenType::NOT;
                        break;
                    case '>':
                        // look for !=
                        if (peek().has_value() && peek().value() == '=') {
                            // is !=
                            consume();
                            token.type = TokenType::IF_GTEQ;
                            break;
                        }
                        token.type = TokenType::IF_GT;
                        break;
                    case '<':
                        // look for <=
                        if (peek().has_value() && peek().value() == '=') {
                            // is <=
                            consume();
                            token.type = TokenType::IF_LTEQ;
                            break;
                        }
                        token.type = TokenType::IF_LT;
                        break;
                    case '+':
                        token.type = TokenType::PLUS;
                        break;
                    case '-':
                        token.type = TokenType::MINUS;
                        break;
                    case '*':
                        token.type = TokenType::MULT;
                        break;
                    case '/':
                        token.type = TokenType::DIV;
                        break;
                    case '%':
                        token.type = TokenType::MOD;
                        break;
                    case '(':
                        token.type = TokenType::PAREN_L;
                        break;
                    case ')':
                        token.type = TokenType::PAREN_R;
                        break;
                    // comments
                    case '~':
                        // look for ~~
                        if (peek().has_value() && peek().value() == '~') {
                            // is ~~
                            consume();
                            while (true) {
                                // ignore everything until ~
                                while (peek().has_value() && peek().value() != '~') {
                                    consume();
                                }
                                // consume the ~
                                if (!peek().has_value()) {
                                    // no ending ~~ :(
                                    throw std::runtime_error(
                                        std::format("Expected ending ~~ at line {}:{}", cur_line_,
                                                    line_index_));
                                }
                                consume();
                                // look for next ~
                                if (!peek().has_value()) {
                                    // no ending ~~ :(
                                    throw std::runtime_error("Expected ending ~~ at ");
                                }
                                if (peek().value() == '~') {
                                    break;
                                }
                            }
                            continue;
                        }
                        // ignore until newline
                        while (peek().has_value() && peek().value() != '\n') {
                            consume();
                        }
                        continue;
                }
                // only capture one newline
                if (token.type != TokenType::NEWLINE_CH || tokens[tokens.size() - 1].type != TokenType::NEWLINE_CH) {
                    tokens.push_back(token);
                }
            }
        }
        return tokens;
    }
};