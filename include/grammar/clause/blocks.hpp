#pragma once
#include "arena.hpp"
#include "grammar/statement/statement.hpp"
#include "pipe.hpp"
#include "tokenizer/tokens.hpp"
#include <variant>

namespace gram {
    struct Line {
        Statement* stmt;

        Line(TokenContext& ctx) {
            // ,
            ctx.tokens.consume_real_token();
            // 'false' is there so we don't consume newlines twice
            stmt = Statement::parse_variant(ctx, false);
        }
    };

    struct Block {
        std::vector<Statement*> stmts;

        Block(TokenContext& ctx) {
            // :
            ctx.tokens.consume_real_token();
            // if we have 'if [expr]: ::'
            // this is valid
            if (!ctx.tokens.is_token(TokenType::END)) {
                // the false doesn't call peek_real_token() but peek()
                ctx.tokens.assert_token(TokenType::NEWLINE_CH, "a newline after ':'", false);
            }

            stmts = Statement::parse_multiple(ctx);
        }

        [[nodiscard]] static std::variant<Block*, Line*> parse_variant(TokenContext& ctx) {
            if (ctx.tokens.is_token(TokenType::COMMA)) {
                return ctx.arena.alloc<Line>(ctx);
            }
            else if (ctx.tokens.is_token(TokenType::COLON)) {
                return ctx.arena.alloc<Block>(ctx);
            }
            ctx.tokens.token_error(
                "Expected a ',' for a line statement or a ':' to start a block scope.");
        }

        static void semanticize(SemanticContext& ctx, std::variant<Block*, Line*>& blockline) {
            struct {
                SemanticContext& ctx;
                void operator()(Block* b) {
                    for (auto& stmt : b->stmts) {
                        stmt->semanticize(ctx);
                    }
                }
                void operator()(Line* l) {
                    l->stmt->semanticize(ctx);
                }
            } visitor{.ctx = ctx};

            std::visit(visitor, blockline);
        }

        static std::string tostring(std::variant<Block*, Line*>& blockline) {
            struct {
                std::string operator()(Block* block) {
                    if (block) {
                        return (":\n" + Statement::tostring(block->stmts, true));
                    }
                    return "";
                }
                std::string operator()(Line* line) {
                    return (", " + line->stmt->tostring());
                }
            } visitor;
            return std::visit(visitor, blockline);
        }
    };

} // namespace gram