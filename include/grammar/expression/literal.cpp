#include "literal.hpp"

gram::Literal::Literal(Pipe<TokenData>& tokens) : Expression(OperatorOrder::PRIOR) {
    // get literal val
    value = tokens.consume().value.value_or("");
    // TODO : identify type from literal
    type = VarType::BOOL;
}