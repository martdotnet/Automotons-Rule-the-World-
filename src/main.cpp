#include "semantics/semantics.hpp"
#include "syntax/syntax.hpp"
#include "tokenizer/tokenizer.hpp"
#include <stdexcept>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        throw std::invalid_argument("You need to pass in a .mtn file path");
    }
    auto file_str = std::string(argv[1]);

    token::Tokenizer izer = token::Tokenizer(file_str);
    auto tokens = izer.parse_buf();

    SyntaxTree tree = SyntaxTree(file_str, tokens);
    gram::Program* prog = tree.analyze_tokens();

    auto semantics = sem::Semantics(file_str, prog);

    return 0;
}