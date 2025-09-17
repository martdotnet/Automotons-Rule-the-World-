#pragma once

#include "arena.hpp"
#include "errors.hpp"
#include "grammar/program.hpp"
#include "pipe.hpp"
#include <vector>

class SyntaxTree {
  private:
    Arena arena_;
    Pipe<token::TokenData> tokens_;
    SyntaxErrors errors_;

  public:
    SyntaxTree(std::string& file, std::vector<token::TokenData>& tokens)
        : errors_(file), tokens_(tokens), arena_() {}

    gram::Program* analyze_tokens() {
        auto ctx = TokenContext(arena_, errors_, tokens_);
        return arena_.alloc<gram::Program>(ctx);
    }

    // printing
    static std::string print_tree(gram::Program* prog) {
        std::string out;
        for (int i = 0; i < prog->stmts.size(); i++) {
            out += prog->stmts[i]->tostring() + '\n';
        }
        return out;
    }
};