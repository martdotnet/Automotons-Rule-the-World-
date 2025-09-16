#pragma once
#include "arena.hpp"
#include "grammar/statement/statement.hpp"
#include "pipe.hpp"
#include "tokenizer/tokens.hpp"
#include <variant>

namespace gram {
    struct Line {
        Statement* stmt;

        Line(Arena& arena, Pipe<TokenData>& tokens) {
            // ,
            tokens.consume_real_token();
            // 'false' is there so we don't consume newlines twice
            stmt = Statement::parse_variant(arena, tokens, false);
        }
    };

    struct Block {
        std::vector<Statement*> stmts;

        Block(Arena& arena, Pipe<TokenData>& tokens) {
            // :
            tokens.consume_real_token();
            // if we have 'if [expr]: ::'
            // this is valid
            if (!tokens.is_token(TokenType::END)) {
                // the false doesn't call peek_real_token() but peek()
                tokens.assert_token(TokenType::NEWLINE_CH, "a newline after ':'", false);
            }

            stmts = Statement::parse_multiple(arena, tokens);
        }

        [[nodiscard]] static std::variant<Block*, Line*> parse_variant(Arena& arena,
                                                                       Pipe<TokenData>& tokens) {
            if (tokens.is_token(TokenType::COMMA)) {
                return arena.alloc<Line>(arena, tokens);
            }
            else if (tokens.is_token(TokenType::COLON)) {
                return arena.alloc<Block>(arena, tokens);
            }
            tokens.token_error(
                "Expected a ',' for a line statement or a ':' to start a block scope.");
        }
    };

    struct BlockLineVisitor {
        std::string operator()(Block* block) {
            if (block) {
                return (":\n" + Statement::tostring(block->stmts, true));
            }
            return "";
        }
        std::string operator()(Line* line) {
            return (", " + Statement::tostring(line->stmt));
        }
    };
} // namespace gram