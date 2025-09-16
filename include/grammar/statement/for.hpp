#pragma once
#include "grammar/clause/blocks.hpp"
#include "grammar/clause/headerc.hpp"
#include "grammar/clause/headersimple.hpp"
#include "statement.hpp"
#include <variant>

namespace gram {
    struct StmtFor : Statement {
        std::variant<ForHeaderC*, ForHeaderSimple*> header;
        std::variant<Block*, Line*> stmts;

        StmtFor(Arena& arena, Pipe<TokenData>& tokens)
            : Statement(tokens.consume_real_token().pos) {
            bool paren = false;
            if (tokens.is_token(TokenType::PAREN_L)) {
                paren = true;
                tokens.consume_real_token();
            }
            // init
            std::variant<StmtInit*, StmtLet*> init;
            tokens.assert_has_token("an let or initialization clause in for header");
            auto init_token = tokens.peek_real_token().value();
            switch (init_token.type) {
                case TokenType::LET:
                    init = arena.alloc<StmtLet>(arena, tokens);
                    break;
                case TokenType::IDENTIFIER:
                    init = arena.alloc<StmtInit>(arena, tokens);
                    break;
                default:
                    tokens.token_error("Expected an let or initialization clause in for header");
            }

            // header
            tokens.assert_has_token("a ';' or 'to' in for header");
            auto header_token = tokens.peek_real_token().value();
            switch (header_token.type) {
                case TokenType::SEMI:
                    header = arena.alloc<ForHeaderC>(init, arena, tokens);
                    break;
                case TokenType::TO:
                    header = arena.alloc<ForHeaderSimple>(init, arena, tokens);
                    break;
                default:
                    tokens.token_error("Expected a ';' or 'to' in for header");
            }

            if (paren) {
                tokens.assert_token(TokenType::PAREN_R, "')' in for header");
                tokens.consume_real_token();
            }

            // stmts
            stmts = Block::parse_variant(arena, tokens);
        }

        [[nodiscard]] static std::string tostring(StmtFor* stmt_for) {
            struct {
                std::string operator()(ForHeaderC* c_header) {
                    std::string header;
                    header += std::visit([](Statement* val) { return Statement::tostring(val); },
                                         c_header->init) +
                              "; " + Expression::tostring(c_header->expr) + "; " +
                              std::visit([](Statement* val) { return Statement::tostring(val); },
                                         c_header->end);
                    return header;
                }
                std::string operator()(ForHeaderSimple* simple_header) {
                    std::string header;
                    header += std::visit([](Statement* val) { return Statement::tostring(val); },
                                         simple_header->init) +
                              " to " + Expression::tostring(simple_header->expr);
                    return header;
                }
            } for_visitor;
            BlockLineVisitor visitor;

            std::string out;
            out += "for " + std::visit(for_visitor, stmt_for->header) +
                   std::visit(visitor, stmt_for->stmts);
            return out;
        }
    };
} // namespace gram