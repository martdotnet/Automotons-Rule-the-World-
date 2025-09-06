#include "expression.hpp"

#include "excall.hpp"
#include "identifier.hpp"
#include "literal.hpp"
#include "not.hpp"
#include "operation.hpp"
#include "prior.hpp"

std::string gram::Expression::assemble() {
    // TODO
    throw std::runtime_error("Not implemented : Expression");
}

std::optional<gram::OperatorType> gram::Expression::get_operator(Pipe<TokenData>& tokens) {
    if (!tokens.peek().has_value()) {
        return {};
    }
    // peek has value
    auto op_token = tokens.peek().value();

    const int OP_TOKEN_START = TokenType::OR;
    const int OP_TOKEN_END = TokenType::MOD;

    // return matching token value
    // see OperatorType and TokenType
    if (op_token.type >= OP_TOKEN_START && op_token.type <= OP_TOKEN_END) {
        return (OperatorType)(op_token.type - OP_TOKEN_START);
    }

    // not a operator
    return {};
}

gram::Expression* gram::Expression::parse_prior(Arena& arena, Pipe<TokenData>& tokens) {
    tokens.assert_has_token("Expected an expression");
    auto token = tokens.peek().value();
    switch (tokens.peek().value().type) {
        case TokenType::IDENTIFIER:
            return arena.alloc<Identifier>(arena, tokens);
            break;
        case TokenType::LITERAL:
            return arena.alloc<Literal>(tokens);
            break;
        case TokenType::NOT:
            return arena.alloc<ExpressionNot>(arena, tokens);
            break;
        case TokenType::PAREN_L:
            return arena.alloc<ExpressionPrior>(arena, tokens);
            break;
        case TokenType::CALL:
            return arena.alloc<ExpressionCall>(arena, tokens);
            break;
        default:
            tokens.token_error("Expected an expression");
    }
}

gram::Expression* gram::Expression::parse_variant(Arena& arena, Pipe<TokenData>& tokens) {
    // must start an expression with a prior OperationOrder
    Expression* expr_left = parse_prior(arena, tokens);

    // look for operation
    auto option_op = get_operator(tokens);
    if (!option_op.has_value()) {
        return expr_left;
    }
    tokens.consume();

    // find next expr
    Expression* expr_right = parse_variant(arena, tokens);

    if (expr_left->order > expr_right->order) {
        // try to cast to upper operation data
        ExpressionOperation* right_op = dynamic_cast<ExpressionOperation*>(expr_right);
        if (right_op) {
            // if succeed, change the order of operations. equivalent to changing 6 * (4 + 5)
            // to (6 * 4) + 5 (when the actual expr is 6 * 4 + 5)
            Expression* mod_expr =
                arena.alloc<ExpressionOperation>(option_op.value(), expr_left, right_op->left);
            right_op->left = mod_expr;
            return right_op;
        }
        else {
            // we failed to convert expr to operation
            tokens.token_error("Could not modify order of operations");
        }
    }
    // otherwise just combine the expressions by value of op
    return arena.alloc<ExpressionOperation>(option_op.value(), expr_left, expr_right);
}