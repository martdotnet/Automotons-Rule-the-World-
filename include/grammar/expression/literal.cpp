#include "literal.hpp"
#include "base.hpp"

gram::Literal::Literal(Pipe<TokenData>& tokens, VarType type)
    : Expression(OperatorOrder::PRIOR), type(type) {
    // get literal val
    value = tokens.consume_real_token().value.value_or("");
}