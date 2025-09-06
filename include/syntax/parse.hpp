#pragma once

#include "grammar/program.hpp"
#include "grammar/expression/expression.hpp"
#include "grammar/clause/declare.hpp"
#include <sstream>
#include <vector>

using namespace gram;

class ParseTree {
  private:
    Arena arena_;
    Pipe<TokenData> tokens_;

  public:
    inline ParseTree(std::vector<TokenData> tokens) : tokens_(std::move(tokens)), arena_() {}

    inline Program* analyze_tokens() {
        return arena_.alloc<Program>(arena_, tokens_);
    }

    struct StmtVisitor {
        std::stringstream stmt_str;
        inline void operator()(Statement* stmt) {
            stmt_str << print_tree(stmt);
        }

        inline void clear() {
            stmt_str.clear();
        }
    };

    // printing
    static std::string print_tree(VarDeclare*);
    static std::string print_tree(Expression*);
    static std::string print_tree(std::vector<Statement*>, bool = false);
    static std::string print_tree(Statement*);
    static std::string print_tree(Program*);
};