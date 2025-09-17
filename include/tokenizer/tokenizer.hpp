#pragma once
#include "pipe.hpp"
#include "tokenizer/tokens.hpp"
#include <format>
#include <fstream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace token {
    class Tokenizer {
      protected:
        Pipe<std::string> contents;

        [[nodiscard]] bool allowed_disrupts(char c) {
            // all characters that can disrupt variable names, keywords, and literals,
            switch (c) {
                case '\t':
                case '\n':
                case ' ':
                case '!':
                case '"':
                case '%':
                case '&':
                case '\'':
                case '(':
                case ')':
                case '*':
                case '+':
                case ',':
                case '-':
                case '.':
                case '/':
                case ':':
                case ';':
                case '<':
                case '=':
                case '>':
                case '[':
                case ']':
                // case '`': // will act as multiline string
                case '|':
                case '~':
                    return true;
                default:
                    return false;
            }
        }

        [[nodiscard]] std::string read_file(std::string path) {
            std::fstream file(path, std::ios::in);
            std::stringstream stream;
            stream << file.rdbuf();
            file.close();
            return stream.str();
        }

        std::unordered_map<std::string, TokenType> keywords = {
            {"if", TokenType::IF},       {"else", TokenType::ELSE},
            {"for", TokenType::FOR},     {"foreach", TokenType::FOREACH},
            {"to", TokenType::TO},       {"in", TokenType::IN},
            {"while", TokenType::WHILE}, {"define", TokenType::DEFINE},
            {"call", TokenType::CALL},   {"break", TokenType::BREAK},
            {"skip", TokenType::SKIP},   {"return", TokenType::RETURN},
            {"let", TokenType::LET},     {"inc", TokenType::INC},
            {"dec", TokenType::DEC},     {"by", TokenType::BY},
            {"or", TokenType::OR},       {"and", TokenType::AND},
            {"not", TokenType::NOT},     {"mod", TokenType::MOD},
            {"true", TokenType::TRUE},   {"false", TokenType::FALSE},
        };

        [[nodiscard]] std::optional<TokenData> match_word(std::string word) {
            if (keywords.count(word)) {
                auto type = keywords[word];
                if (type == TokenType::TRUE || type == TokenType::FALSE) {
                    return TokenData(type, word, contents.find_prev_pos(word.length()));
                }

                return TokenData(type, {}, contents.find_prev_pos(word.length()));
            }
            return {};
        }

        std::unordered_map<std::string, TokenType> double_interrupts = {
            {"::", TokenType::END},
            {"==", TokenType::IF_EQ},
            {"!=", TokenType::IF_NEQ},
            {">=", TokenType::IF_GTEQ},
            {"<=", TokenType::IF_LTEQ},
            {"||", TokenType::OR},
            {"&&", TokenType::AND},
            // multi-line comment (not token)
            {"~~", TokenType::MULTILINE_COMMENT},
        };
        std::unordered_map<char, TokenType> interrupts = {
            {'\n', TokenType::NEWLINE_CH},
            {';', TokenType::SEMI},
            {':', TokenType::COLON},
            {',', TokenType::COMMA},
            {'[', TokenType::BRACK_L},
            {']', TokenType::BRACK_R},
            {'.', TokenType::PERIOD},
            {'!', TokenType::NOT},
            {'>', TokenType::IF_GT},
            {'<', TokenType::IF_LT},
            {'+', TokenType::PLUS},
            {'-', TokenType::MINUS},
            {'*', TokenType::MULT},
            {'/', TokenType::DIV},
            {'%', TokenType::MOD},
            {'(', TokenType::PAREN_L},
            {')', TokenType::PAREN_R},
            {'=', TokenType::EQUALS},
            // spaces
            {' ', TokenType::SPACE},
            {'\t', TokenType::TAB},
            // strings
            {'"', TokenType::QUOTE},
            {'\'', TokenType::APOST},
            // comment
            {'~', TokenType::COMMENT},
        };

        std::optional<TokenData> match_interrupt() {
            // check single
            if (contents.peek().has_value() && allowed_disrupts(contents.peek().value())) {
                // check double interrupt
                if (contents.peek(1).has_value() && allowed_disrupts(contents.peek(1).value())) {
                    std::string double_peek = "";
                    // insert double chars
                    double_peek.push_back(contents.peek().value());
                    double_peek.push_back(contents.peek(1).value());
                    // check if matches double interrupt map
                    if (double_interrupts.count(double_peek)) {
                        // consume double peeks
                        contents.consume();
                        contents.consume();

                        TokenType ival = double_interrupts[double_peek];
                        if (ival != TokenType::MULTILINE_COMMENT) {
                            // construt token
                            const int INTERRUPT_LEN = 2;
                            return TokenData(ival, {}, contents.find_prev_pos(INTERRUPT_LEN));
                        }
                        else {
                            // we have multi-line comment
                            // ignore until we get ~~ as future chars
                            while (contents.peek().has_value() && contents.peek(1).has_value()) {
                                // if we get ~~
                                if (contents.peek().value() == '~' &&
                                    contents.peek(1).value() == '~') {
                                    // consume ~~ and return
                                    contents.consume();
                                    contents.consume();
                                    return {};
                                }
                                contents.consume();
                            }
                            // otherwise we reach EOF without ~~
                            throw std::runtime_error(
                                std::format("Expected closing '~~' but reached end of file {}",
                                            contents.find_prev_pos()));
                        }
                    }
                }
                // we have single interrupt
                char rupt = contents.peek().value();
                if (interrupts.count(rupt)) {
                    contents.consume();
                    // we caught a value
                    auto rval = interrupts[rupt];
                    // these aren't token data types
                    if (rval == TokenType::SPACE || rval == TokenType::TAB) {
                        return {};
                    }
                    else if (rval == TokenType::COMMENT) {
                        while (contents.peek().has_value() && contents.peek().value() != '\n') {
                            contents.consume();
                        }
                        return {};
                    }
                    // these are
                    else if (rval == TokenType::QUOTE || rval == TokenType::APOST) {
                        auto token = TokenData(TokenType::LITERAL_STRING, "", Position(0, 0));
                        char end_str = rval == TokenType::QUOTE ? '"' : '\'';
                        while (contents.peek().has_value()) {
                            if (contents.peek().value() == end_str) {
                                contents.consume();
                                token.pos = contents.find_prev_pos(token.value->length());
                                return token;
                            }
                            else if (contents.peek().value() == '\n') {
                                break;
                            }
                            token.value->push_back(contents.consume());
                        }
                        throw std::runtime_error(std::format("Expected closing {} at line {}",
                                                             end_str, contents.find_prev_pos()));
                    }
                    else {
                        return TokenData(rval, {}, contents.find_prev_pos(1));
                    }
                }
            }
            return {};
        }

        std::optional<TokenData> parse_word() {
            std::string partition = "";

            if (!contents.peek().has_value()) return {};

            // used to determine var names and literals
            bool is_num = isdigit(contents.peek().value());
            bool is_var = (isalpha(contents.peek().value()) || contents.peek().value() == '_');

            // get word
            while (contents.peek().has_value() && !allowed_disrupts(contents.peek().value())) {
                char c = contents.consume();
                partition.push_back(c);
                // see if c breaks qualifications
                if (is_var && !isalnum(c) && c != '_') {
                    is_var = false;
                }
                if (is_num && !isdigit(c)) {
                    is_num = false;
                }
            }

            // if we don't have a word
            if (partition.length() <= 0) {
                return {}; // nothing
            }

            // match word to token
            auto matched_keyword = match_word(partition);
            if (matched_keyword.has_value()) {
                return matched_keyword;
            }
            else if (is_num) {
                TokenData token(TokenType::LITERAL_NUM, partition,
                                contents.find_prev_pos(partition.length()));
                return token;
            }
            else if (is_var) {
                TokenData token(TokenType::IDENTIFIER, partition,
                                contents.find_prev_pos(partition.length()));
                return token;
            }
            // don't give an error yet. once we go to syntax parsing, we get a more descriptive
            // error
            return TokenData(TokenType::UNKNOWN, partition,
                             contents.find_prev_pos(partition.length()));
        }

      public:
        Tokenizer(std::string file) : contents(read_file(file)) {}
        Tokenizer(const char* path) : contents(read_file(path)) {}

        std::vector<TokenData> parse_buf() {
            std::vector<TokenData> tokens;

            while (contents.peek().has_value()) {
                // parse word

                auto word_token = parse_word();
                if (word_token.has_value()) {
                    tokens.push_back(word_token.value());
                }

                // we parsed a word and was interrupted by a special char
                // determine token from interrupt
                while (contents.peek().has_value() && allowed_disrupts(contents.peek().value())) {
                    auto interrupt = match_interrupt();
                    if (interrupt.has_value() &&
                        (tokens.size() <= 0 || interrupt.value().type != TokenType::NEWLINE_CH ||
                         tokens[tokens.size() - 1].type != TokenType::NEWLINE_CH)) {
                        // only count one newline
                        tokens.push_back(interrupt.value());
                    }
                }
            }
            return tokens;
        }
    };
} // namespace token