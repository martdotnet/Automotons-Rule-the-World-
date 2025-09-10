#pragma once

#include "grammar/clause/blocks.hpp"
#include "grammar/clause/declare.hpp"
#include "grammar/expression/expression.hpp"
#include "grammar/program.hpp"
#include <vector>

using namespace gram;

class ParseTree {
  private:
    Arena arena_;
    Pipe<TokenData> tokens_;

    struct BlockLineVisitor {
        std::string operator()(Block* block) {
            if (block) {
                return (":\n" + ParseTree::print_tree(block->stmts, true));
            }
            return "";
        }
        std::string operator()(Line* line) {
            return (", " + ParseTree::print_tree(line->stmt) + '\n');
        }
    };
    struct StatementVisitor {
        std::string operator()(Statement* stmt) {
            return ParseTree::print_tree(stmt);
        }
    };

  public:
    ParseTree(std::vector<TokenData> tokens) : tokens_(std::move(tokens)), arena_() {}

    Program* analyze_tokens() {
        return arena_.alloc<Program>(arena_, tokens_);
    }

    // printing
    static std::string print_tree(VarDeclare*);
    static std::string print_tree(Expression*);
    static std::string print_tree(std::vector<Statement*>, bool = false);
    static std::string print_tree(Statement*);
    static std::string print_tree(Program*);
    static std::string print_tree(OperatorType);
};