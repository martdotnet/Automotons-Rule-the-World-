#include "headersimple.hpp"

gram::ForHeaderSimple::ForHeaderSimple(std::variant<StmtInit*, StmtLet*> init, Arena& arena,
                                       Pipe<TokenData>& tokens)
    : init(init) {
    // to
    tokens.consume_real_token();
    // expr
    expr = Expression::parse_variant(arena, tokens);
}

std::string gram::ForHeaderSimple::assemble() {
    throw std::runtime_error("Not implemented : ForHeaderSimple");
}