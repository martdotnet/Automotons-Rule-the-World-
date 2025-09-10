#include "tokenizer/tokenizer.hpp"
#include "syntax/parse.hpp"
#include <stdexcept>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        throw std::invalid_argument("You need to pass in a .mtn file path");
    }
    Tokenizer izer(argv[1]);
    auto tokens = izer.parse_buf();

    ParseTree tree(tokens);
    Program* prog = tree.analyze_tokens();

    std::cout << tree.print_tree(prog) << std::endl;
    
    return 0;
}