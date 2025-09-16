#pragma once
#include "grammar/clause/blocks.hpp"
#include "grammar/clause/declare.hpp"
#include "statement.hpp"
#include <variant>
#include <vector>

namespace gram {
    struct StmtDefine : Statement {
        VarDeclare* var;
        std::vector<VarDeclare*> params;
        std::variant<Block*, Line*> stmts;

        StmtDefine(Arena& arena, Pipe<TokenData>& tokens)
            : Statement(tokens.consume_real_token().pos), params(), stmts() {
            var = arena.alloc<VarDeclare>(arena, tokens);
            // ( params )
            tokens.assert_token(TokenType::PAREN_L, "'('");
            tokens.consume_real_token();
            if (tokens.is_token(TokenType::IDENTIFIER)) {
                params.push_back(arena.alloc<VarDeclare>(arena, tokens));
                while (tokens.is_token(TokenType::COMMA)) {
                    tokens.consume_real_token();
                    // must be param
                    params.push_back(arena.alloc<VarDeclare>(arena, tokens));
                }
            }
            tokens.assert_token(TokenType::PAREN_R, "'('");
            tokens.consume_real_token();

            // stmts
            stmts = Block::parse_variant(arena, tokens);
        }

        [[nodiscard]] static std::string tostring(StmtDefine* define) {
            BlockLineVisitor visitor;
            std::string out;
            out += "define " + VarDeclare::tostring(define->var) + "(";
            for (int i = 0; i < define->params.size(); i++) {
                out += VarDeclare::tostring(define->params[i]);
                if (i != define->params.size() - 1) {
                    out += ", ";
                }
            }
            out += ")" + std::visit(visitor, define->stmts);
            return out;
        }
    };
} // namespace gram