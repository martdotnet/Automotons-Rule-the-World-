#include "semantics/semantics.hpp"
#include "syntax/syntax.hpp"
#include "tokenizer/tokenizer.hpp"
#include <stdexcept>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        throw std::invalid_argument("You need to pass in a .mtn file path");
    }
    token::Tokenizer izer(argv[1]);
    auto tokens = izer.parse_buf();

    SyntaxTree tree{tokens};
    gram::Program* prog = tree.analyze_tokens();

    auto file_str = std::string(argv[1]);
    auto semantics = sem::Semantics(file_str, prog);

    return 0;
}