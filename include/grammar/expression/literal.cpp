#include "literal.hpp"
#include "base.hpp"
#include "expression.hpp"
#include "pipe.hpp"

gram::Literal::Literal(TokenContext& ctx, LiteralType type)
    : Expression(OperatorOrder::PRIOR, ctx.tokens.peek_real_token()->pos), type(type) {
    parse(ctx);
}

void gram::Literal::parse(TokenContext& ctx) {
    // get literal val
    value = ctx.tokens.consume_real_token().value.value_or("");
}

VarType gram::Literal::resolve(SemanticContext& ctx) {
    return static_cast<VarType::Kind>(type);
}

std::string gram::Literal::tostring() {
    switch (type) {
        case LiteralType::UNKNOWN:
            return "<unknown " + value + ">";
        case LiteralType::BOOL:
        case LiteralType::NUMBER:
            return value;
        case LiteralType::STRING:
            return '\'' + value + '\'';
        case LiteralType::NONE:
            return "<none>";
        default:
            return "unknown";
    }
}