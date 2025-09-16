#pragma once
#include "grammar/clause/blocks.hpp"
#include "grammar/clause/declare.hpp"
#include "grammar/expression/identifier.hpp"
#include "statement.hpp"
#include <variant>

namespace gram {
    struct StmtForeach : Statement {
        VarDeclare* var;
        Identifier* id;
        std::variant<Block*, Line*> stmts;

        StmtForeach(Arena& arena, Pipe<TokenData>& tokens)
            : Statement(tokens.consume_real_token().pos) {
            // optional parentheses
            bool paren = false;
            if (tokens.is_token(TokenType::PAREN_L)) {
                tokens.consume_real_token();
                paren = true;
            }

            tokens.assert_token(TokenType::LET, "'let'");
            tokens.consume_real_token();
            var = arena.alloc<VarDeclare>(arena, tokens);
            tokens.assert_token(TokenType::IN, "'in'");
            tokens.consume_real_token();
            id = arena.alloc<Identifier>(arena, tokens);

            if (paren) {
                tokens.assert_token(TokenType::PAREN_R, "')'");
                tokens.consume_real_token();
            }

            if (tokens.is_token(TokenType::COMMA)) {
                stmts = arena.alloc<Line>(arena, tokens);
            }
            else if (tokens.is_token(TokenType::COLON)) {
                stmts = arena.alloc<Block>(arena, tokens);
            }
        }

        [[nodiscard]] static std::string tostring(StmtForeach* foreach) {
            BlockLineVisitor visitor;
            std::string out;
            out += "foreach let " + VarDeclare::tostring(foreach->var) + " in " +
                   Identifier::tostring(foreach->id) + std::visit(visitor, foreach->stmts);
            return out;
        }
    };
} // namespace gram