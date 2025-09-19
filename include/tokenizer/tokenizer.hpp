#pragma once
#include "pipe.hpp"
#include "tokenizer/tokens.hpp"
#include "tokens.hpp"
#include <array>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <format>
#include <fstream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

namespace token {
    class Tokenizer {
      private:
        size_t tab_size_;

        struct ParsingContext {
            std::vector<TokenData> tokens;
            bool is_num_candidate;
            bool is_var_candidate;
            bool newline_blocked;
            ParsingContext()
                : newline_blocked(false), is_num_candidate(false), is_var_candidate(false) {}
        };

        static const std::unordered_map<std::string_view, TokenType>& keywords() {
            static const auto INIT_KEYWORDS = [] {
                std::unordered_map<std::string_view, TokenType> tmp_keywords{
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
                return tmp_keywords;
            }();
            return INIT_KEYWORDS;
        }

        static const std::unordered_map<std::string_view, TokenType>& double_interrupts() {
            static const auto INIT_DBL_INTERRUPTS = [] {
                std::unordered_map<std::string_view, TokenType> tmp_double_interrupts{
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
                return tmp_double_interrupts;
            }();
            return INIT_DBL_INTERRUPTS;
        }

        static constexpr auto MAX_CHAR = 256;
        static const std::array<TokenType, MAX_CHAR>& interrupts() {
            static const auto INIT_INTERRUPTS = [] {
                std::array<TokenType, MAX_CHAR> tmp_interrupts;
                // fill arr with unknown tokens
                tmp_interrupts.fill(TokenType::UNKNOWN);
                // init tokens
                tmp_interrupts['\n'] = TokenType::NEWLINE_CH;
                tmp_interrupts['\r'] = TokenType::NEWLINE_CH;
                tmp_interrupts[';'] = TokenType::SEMI;
                tmp_interrupts[':'] = TokenType::COLON;
                tmp_interrupts[','] = TokenType::COMMA;
                tmp_interrupts['['] = TokenType::BRACK_L;
                tmp_interrupts[']'] = TokenType::BRACK_R;
                tmp_interrupts['.'] = TokenType::PERIOD;
                tmp_interrupts['!'] = TokenType::NOT;
                tmp_interrupts['>'] = TokenType::IF_GT;
                tmp_interrupts['<'] = TokenType::IF_LT;
                tmp_interrupts['+'] = TokenType::PLUS;
                tmp_interrupts['-'] = TokenType::MINUS;
                tmp_interrupts['*'] = TokenType::MULT;
                tmp_interrupts['/'] = TokenType::DIV;
                tmp_interrupts['%'] = TokenType::MOD;
                tmp_interrupts['('] = TokenType::PAREN_L;
                tmp_interrupts[')'] = TokenType::PAREN_R;
                tmp_interrupts['='] = TokenType::EQUALS;
                // spaces
                tmp_interrupts[' '] = TokenType::SPACE;
                tmp_interrupts['\t'] = TokenType::TAB;
                // strings
                tmp_interrupts['"'] = TokenType::QUOTE;
                tmp_interrupts['`'] = TokenType::GRAVE;
                tmp_interrupts['\''] = TokenType::APOST;
                // comment
                tmp_interrupts['~'] = TokenType::COMMENT;
                return tmp_interrupts;
            }();
            return INIT_INTERRUPTS;
        }

      protected:
        Pipe<std::string> contents;
        [[nodiscard]] std::string read_file(std::string path) {
            std::fstream file(path, std::ios::in);
            std::stringstream stream;
            stream << file.rdbuf();
            file.close();
            return stream.str();
        }

        [[nodiscard]] bool is_disruptive(char c) {
            // all characters that can disrupt variable names, keywords, and literals,
            switch (c) {
                case '\t':
                case '\n':
                case '\r':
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
                case '`':
                case '|':
                case '~':
                    return true;
                default:
                    return false;
            }
        }

        [[nodiscard]] std::optional<TokenData> match_word(std::string word) {
            auto iter = keywords().find(word);
            if (iter == keywords().end()) return {};
            //
            auto type = iter->second;
            // true and false are literals so we pass value
            auto val = type == TokenType::TRUE || type == TokenType::FALSE
                           ? word
                           : std::optional<std::string>{};

            return TokenData(type, val, contents.find_prev_pos(word.length()));
        }

        [[nodiscard]] std::optional<TokenData> match_double_interrupt() {
            // get next 2 characters
            constexpr int DOUBLE_INTERRUPT_LEN = 2;
            auto interrupt = contents.span(DOUBLE_INTERRUPT_LEN);
            if (!interrupt.has_value()) return {};

            // if interrupt char are in map
            auto tok = double_interrupts().find(interrupt.value());
            if (tok != double_interrupts().end()) {
                auto pos = contents.find_prev_pos();
                // consume both interrupt chars
                contents.consume();
                contents.consume();

                // if multiline, don't make a token
                if (tok->second == TokenType::MULTILINE_COMMENT) {
                    handle_multiline_comment();
                    return {};
                }

                // construct token data
                return TokenData(tok->second, {}, pos);
            }
            // not double interrupt
            return {};
        }

        [[nodiscard]] std::optional<TokenData> match_interrupt(ParsingContext& ctx) {
            auto interrupt = contents.peek();
            if (!interrupt.has_value()) return {};

            auto type = interrupts()[interrupt.value()];
            // not an interrupt
            if (type == TokenType::UNKNOWN) return {};

            // consume since we matched interrupt
            contents.consume();
            // these aren't token data types
            switch (type) {
                case SPACE:
                case TAB:
                    return {};
                case NEWLINE_CH:
                    if (!take_newline(ctx)) return {};
                    break;
                case COMMENT:
                    handle_comment();
                    return {};
                case BRACK_L:
                case PAREN_L:
                    ctx.newline_blocked = true;
                    break;
                case BRACK_R:
                case PAREN_R:
                    ctx.newline_blocked = false;
                    break;
                case QUOTE:
                case APOST:
                    return handle_string(type == TokenType::QUOTE);
                case GRAVE:
                    return handle_multiline_string();
                default:
                    break;
            }
            return TokenData(type, {}, contents.find_prev_pos(1));
        }

        std::string parse_span(ParsingContext& ctx) {
            // if there are no chars left or the next character is a grammar special char
            if (!contents.peek().has_value() || is_disruptive(contents.peek().value())) {
                return "";
            }

            std::string span = "";
            // first span character is special, do manually
            auto current = contents.peek().value();
            ctx.is_num_candidate = isdigit(current);
            ctx.is_var_candidate = (isalpha(current) || current == '_');
            span += contents.consume();

            while (contents.peek().has_value()) {
                current = contents.peek().value();
                if (is_disruptive(current)) {
                    return span;
                }
                // check candidacy
                ctx.is_num_candidate = ctx.is_num_candidate && isdigit(current);
                ctx.is_var_candidate = ctx.is_var_candidate && (isalnum(current) || current == '_');
                // add to span
                span += contents.consume();
            }
            return span;
        }

        std::optional<TokenData> parse_word(ParsingContext& ctx) {
            auto word = parse_span(ctx);
            if (word == "") {
                return {};
            }

            // match word to token
            auto matched_keyword = match_word(word);
            if (matched_keyword.has_value()) {
                return matched_keyword;
            }
            else if (ctx.is_num_candidate) {
                // check if float
                if (contents.is_char('.')) {
                    // consume '.'
                    contents.consume();
                    // get rest of float
                    auto rest = parse_span(ctx);
                    // assert next char is not '.'
                    if (contents.is_char('.')) {
                        throw std::runtime_error("Tried to parse a run-on float.");
                    }

                    // when we call parse_span, it will mutate ctx.is_num_candidate
                    // to check if rest is a number
                    if (rest != "" && ctx.is_num_candidate) {
                        // combine spans as token
                        auto val = word + '.' + rest;
                        return TokenData(TokenType::LITERAL_NUM, val,
                                         contents.find_prev_pos(val.length()));
                    }
                    // else
                    throw std::runtime_error(std::format(
                        "Tried to parse a number float '{}' but has no suffix number after '.'.",
                        word + '.'));
                }
                // regular num
                TokenData token(TokenType::LITERAL_NUM, word,
                                contents.find_prev_pos(word.length()));
                return token;
            }
            else if (ctx.is_var_candidate) {
                TokenData token(TokenType::IDENTIFIER, word, contents.find_prev_pos(word.length()));
                return token;
            }
            // don't give an error yet. once we go to syntax parsing, we get a more descriptive
            // error
            return TokenData(TokenType::UNKNOWN, word, contents.find_prev_pos(word.length()));
        }

        void handle_comment() {
            // skip all until newline
            while (contents.peek().has_value() && contents.peek().value() != '\n' &&
                   contents.peek().value() != '\r') {
                contents.consume();
            }
        }

        void handle_multiline_comment() {
            // start as ~~ so size is 2
            size_t size = 2;
            // we have multi-line comment
            // ignore until we get ~~ as future chars
            while (contents.peek().has_value() && contents.peek(1).has_value()) {
                // if we get ~~
                if (contents.peek().value() == '~' && contents.peek(1).value() == '~') {
                    // consume ~~ and return
                    contents.consume();
                    size++;
                    contents.consume();
                    size++;
                    return;
                }
                contents.consume();
                size++;
            }
            // otherwise we reach EOF without ~~
            throw std::runtime_error(std::format("Expected closing '~~' but reached end of file {}",
                                                 contents.find_prev_pos(size)));
        }

        TokenData handle_string(bool is_quote) {
            // construct data first then mutate it
            auto token = TokenData(TokenType::LITERAL_STRING, "", Position(0, 0));
            char end_str = is_quote ? '"' : '\'';

            while (contents.peek().has_value()) {
                auto cval = contents.consume();
                if (cval == end_str) {
                    // is ' or "
                    // get start pos of string
                    token.pos = contents.find_prev_pos(token.value->length() + 1);
                    return token;
                }
                else if (cval == '\\') {
                    char esc = handle_escaped_character();
                    // ignore (newline) after '\' character
                    // allows multiline strings using '\'
                    if (esc == -1) continue;

                    token.value->push_back(esc);
                    continue;
                }
                else if (cval == '\n' || cval == '\r') {
                    break;
                }
                token.value->push_back(cval);
            }
            throw std::runtime_error(
                std::format("Expected closing <{}> at line {}", end_str, contents.find_prev_pos()));
        }

        TokenData handle_multiline_string() {
            // actual line, indent amt, then newline amt
            std::vector<std::tuple<std::string, size_t, size_t>> lines;
            size_t least_indent = SIZE_MAX;
            // for current line
            std::string cur_line = "";
            size_t cur_indent = 0;
            size_t cur_newlines = 0;
            bool indenting = true;
            // for final string compression
            std::stringstream sstream;

            while (contents.peek().has_value()) {
                auto cval = contents.consume();
                switch (cval) {
                    case ' ':
                        if (indenting) {
                            cur_indent++;
                            continue;
                        }
                        break;
                    case '\t':
                        if (indenting) {
                            cur_indent += tab_size_;
                            continue;
                        }
                        break;
                    case '\n':
                    case '\r':
                        // if we just got whitespace
                        if (indenting) {
                            // continue current but mark newline
                            cur_newlines++;
                            // ignore indents for this line
                            cur_indent = 0;
                            continue;
                        }
                        // set indent if lesser
                        if (cur_indent < least_indent) least_indent = cur_indent;
                        // make new line
                        lines.push_back(std::make_tuple(cur_line, cur_indent, cur_newlines));
                        // reset
                        // (may reset tuple)
                        cur_line = "";
                        cur_indent = 0;
                        cur_newlines = 0;
                        indenting = true;
                        continue;
                    case '`':
                        // take care of leftover current
                        if (!indenting) {
                            // set indent if lesser
                            if (cur_indent < least_indent) least_indent = cur_indent;
                            // make new line
                            lines.push_back(std::make_tuple(cur_line, cur_indent, cur_newlines));
                        }

                        // if all indents == 0, then least_indent = SIZE_MAX
                        if (least_indent == SIZE_MAX) least_indent = 0;
                        // compress lines into final string
                        for (int i = 0; i < lines.size(); i++) {
                            // do prev newlines
                            if (i == 0 && std::get<2>(lines[i]) > 0) std::get<2>(lines[i])--;
                            auto newlines = std::get<2>(lines[i]);
                            for (int j = 0; j < newlines; j++) {
                                sstream << '\n';
                            }
                            // do indent
                            auto indent = std::get<1>(lines[i]) - least_indent;
                            for (int j = 0; j < indent; j++) {
                                sstream << ' ';
                            }
                            // do line
                            sstream << std::get<0>(lines[i]);
                            // do post newline(s)
                            if (i != lines.size() - 1) {
                                sstream << '\n';
                            }
                            else if (indenting) {
                                for (int k = 0; k <= cur_newlines; k++) {
                                    sstream << '\n';
                                }
                            }
                        }
                        return TokenData(TokenType::LITERAL_STRING, sstream.str(),
                                         contents.find_prev_pos(sstream.str().length() + 1));
                    case '\\':
                        indenting = false;
                        // set cval to esc char to add
                        cval = handle_escaped_character();
                        // ignore (newline) after '\' character allows newline
                        // in string without pushing a newline character
                        if (cval == -1) continue;
                    default:
                        // any other char means we're not indenting
                        indenting = false;
                        break;
                }
                // add char
                cur_line.push_back(cval);
            }
            throw std::runtime_error(
                std::format("Expected closing <`> at line {}", contents.find_prev_pos()));
        }

        char handle_escaped_character() {
            // if there no char after '\' in a string throw error
            if (!contents.peek().has_value()) {
                throw std::runtime_error(
                    std::format("Expected an valid escape character after '\\' at line {}",
                                contents.find_prev_pos()));
            }
            // get escaped char
            auto escaped_cval = contents.consume();
            switch (escaped_cval) {
                case '\n':
                case '\r':
                    // if newline after \ in string, ignore newline and continue
                    return -1;
                case '\"':
                    return '\"';
                case '\'':
                    return '\'';
                case '`':
                    return '`';
                case '\\':
                    return '\\';
                case 'n':
                    return '\n';
                case 't':
                    return '\t';
                default:
                    break;
            }
            // throw error if not valid escape char
            throw std::runtime_error(
                std::format("Expected an valid escape character after '\\' at line {}",
                            contents.find_prev_pos(1)));
        }

        bool take_newline(ParsingContext& ctx) {
            if (ctx.newline_blocked) return false;
            if (ctx.tokens.size() == 0) return false;
            auto prev = ctx.tokens[ctx.tokens.size() - 1].type;
            // do not take newline if prev token matches cases
            switch (prev) {
                case NEWLINE_CH:
                case EQUALS:
                case COMMA:
                // operators
                case OR:
                case AND:
                case NOT:
                case IF_EQ:
                case IF_NEQ:
                case IF_GT:
                case IF_LT:
                case IF_GTEQ:
                case IF_LTEQ:
                case PLUS:
                case MINUS:
                case MULT:
                case DIV:
                case MOD:
                    return false;
                // other tokens will take the newline if its there
                default:
                    return true;
            }
        }

      public:
        // tab size is only for multiline strings currently
        static constexpr int DEFAULT_TAB_SPACE_SIZE = 4;

        Tokenizer(std::string&& buf, int tab_size = DEFAULT_TAB_SPACE_SIZE)
            : contents(std::move(buf)), tab_size_(tab_size) {}
        Tokenizer(const char* path, int tab_size = DEFAULT_TAB_SPACE_SIZE)
            : Tokenizer(read_file(path), tab_size) {}

        std::vector<TokenData> parse_buf() {
            auto ctx = ParsingContext();

            while (contents.peek().has_value()) {
                // if char is special token
                if (is_disruptive(contents.peek().value())) {
                    // try to match double first
                    if (auto dbl_int = match_double_interrupt()) {
                        ctx.tokens.push_back(*dbl_int);
                    }
                    // then try single
                    else if (auto interr = match_interrupt(ctx)) {
                        ctx.tokens.push_back(*interr);
                    }
                }
                else {
                    // parse word
                    if (auto word = parse_word(ctx)) {
                        ctx.tokens.push_back(*word);
                    }
                }
            }
            return ctx.tokens;
        }
    };
} // namespace token