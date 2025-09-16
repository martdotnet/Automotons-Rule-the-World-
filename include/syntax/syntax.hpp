#pragma once

#include "grammar/program.hpp"
#include <vector>

class SyntaxTree {
  private:
    Arena arena_;
    Pipe<token::TokenData> tokens_;

  public:
    SyntaxTree(std::vector<token::TokenData> tokens) : tokens_(std::move(tokens)), arena_() {}

    gram::Program* analyze_tokens() {
        return arena_.alloc<gram::Program>(arena_, tokens_);
    }

    // printing
    static std::string print_tree(gram::Program* prog) {
        std::string out;

        for (int i = 0; i < prog->stmts.size(); i++) {
            out += gram::Statement::tostring(prog->stmts[i]) + '\n';
        }
        return out;
    }
};