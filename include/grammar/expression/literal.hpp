#pragma once
#include "base.hpp"
#include "expression.hpp"

namespace gram {
    struct Literal : Expression {
        LiteralType type;
        std::string value;

        Literal(Pipe<TokenData>& tokens, LiteralType type)
            : Expression(OperatorOrder::PRIOR, tokens.peek_real_token()->pos), type(type) {
            // get literal val
            value = tokens.consume_real_token().value.value_or("");
        }

        [[nodiscard]] static std::string tostring(Literal* lit) {
            switch (lit->type) {
                case LiteralType::UNKNOWN:
                    return "<unknown " + lit->value + ">";
                case LiteralType::BOOL:
                case LiteralType::NUMBER:
                    return lit->value;
                case LiteralType::STRING:
                    return '\'' + lit->value + '\'';
                case LiteralType::NONE:
                    return "<none>";
                default:
                    return "unknown";
            }
        }
    };
} // namespace gram