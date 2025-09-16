#include "expression.hpp"
#include "all.hpp"
#include "base.hpp"
#include <algorithm>
#include <stdexcept>

std::optional<gram::OperatorType> gram::Expression::get_operator(TokenType token) {
    const int OP_TOKEN_START = TokenType::OR;
    const int OP_TOKEN_END = TokenType::MOD;

    // return matching token value
    // see OperatorType and TokenType
    if (token >= OP_TOKEN_START && token <= OP_TOKEN_END) {
        return (OperatorType)(token - OP_TOKEN_START);
    }

    // not a operator
    return {};
}

gram::Expression* gram::Expression::parse_prior(Arena& arena, Pipe<TokenData>& tokens) {
    tokens.assert_has_token("Expected an expression");
    auto token = tokens.peek_real_token().value();

    if (token.type == TokenType::IDENTIFIER) {
        auto id = arena.alloc<Identifier>(arena, tokens);
        // check if id holds a function
        if (tokens.peek_real_token().has_value() &&
            tokens.peek_real_token()->type == TokenType::PAREN_L) {
            return arena.alloc<ExpressionCall>(arena, tokens, id);
        }
        return id;
    }

    switch (token.type) {
        case TokenType::LITERAL_NUM:
            return arena.alloc<Literal>(tokens, LiteralType::NUMBER);
        case TokenType::LITERAL_STRING:
            return arena.alloc<Literal>(tokens, LiteralType::STRING);
        case TokenType::TRUE:
        case TokenType::FALSE:
            return arena.alloc<Literal>(tokens, LiteralType::BOOL);
        case TokenType::NOT:
            return arena.alloc<ExpressionNot>(arena, tokens);
        case TokenType::PAREN_L:
            return arena.alloc<ExpressionPrior>(arena, tokens);
        case TokenType::PLUS:
        case TokenType::MINUS:
            return arena.alloc<ExpressionUnary>(arena, tokens);
        default:
            tokens.token_error("Expected an expression");
    }
}

gram::Expression* gram::Expression::parse_variant(Arena& arena, Pipe<TokenData>& tokens) {
    // This is a array of possible jumps when we break out of an array
    Expression* last_of_order[static_cast<int>(OperatorOrder::COUNT)];
    std::fill_n(last_of_order, static_cast<int>(OperatorOrder::COUNT), nullptr);
    int last_order;

    // get first prior (required)
    auto first_prior = parse_prior(arena, tokens);
    last_order = static_cast<int>(OperatorOrder::PRIOR);
    last_of_order[last_order] = first_prior;

    // we call this more than once
    auto append_expr = [&arena, &last_of_order, &last_order](Expression* owner, Expression* prior,
                                                             OperatorType op, OperatorOrder order,
                                                             Position operation_pos) {
        // if current op is higher prio than last order
        // switch order of operations
        if (order > owner->order) {
            // cast to operation
            auto exop = dynamic_cast<gram::ExpressionOperation*>(owner);
            if (!exop) {
                throw std::runtime_error("Couldn't modify order of operations");
            }
            // create op that switches order of operations
            auto new_expr =
                arena.alloc<gram::ExpressionOperation>(op, prior, exop->left, operation_pos);
            //
            exop->left = new_expr;
            last_order = static_cast<int>(order);
            last_of_order[last_order] = new_expr;
        }
        // just combine ops
        else {
            // owner order > order
            auto new_expr = arena.alloc<ExpressionOperation>(op, prior, owner, operation_pos);
            last_order = static_cast<int>(order);
            // set all higher orders to nullptr
            std::fill(last_of_order + last_order,
                      last_of_order + static_cast<int>(OperatorOrder::COUNT), nullptr);
            // we have a new expr of order order
            last_of_order[last_order] = new_expr;
        }
    };

    while (true) {
    start_loop:
        // then get operator
        if (!tokens.peek_real_token().has_value()) {
            break;
        }
        auto op = get_operator(tokens.peek_real_token()->type);
        if (!op.has_value()) {
            break;
        }
        auto op_token = tokens.consume_real_token();
        // then another prior required after op
        auto cur_prior = parse_prior(arena, tokens);
        auto order = ExpressionOperation::get_operation_order(*op);

        // then reduce expressions to operation
        if ((int)order > last_order) {
            append_expr(last_of_order[last_order], cur_prior, *op, order, op_token.pos);
            continue;
        }
        for (int i = (int)order - 1; i >= 0; i--) {
            if (last_of_order[i]) {
                // if there is an expression of order i
                // we can switch order of operations
                append_expr(last_of_order[i], cur_prior, *op, order, op_token.pos);
                goto start_loop;
            }
        }
        append_expr(last_of_order[last_order], cur_prior, *op, order, op_token.pos);
    }

    // return lowest order of expr
    for (int i = 0; i < static_cast<int>(OperatorOrder::COUNT); i++) {
        if (last_of_order[i]) {
            return last_of_order[i];
        }
    }
    // should never happen but makes compiler happy
    throw std::runtime_error("If this message is shown, something horrible has occurred");
}

std::string gram::Expression::tostring(Expression* expr) {
    if (ExpressionOperation* oper = dynamic_cast<ExpressionOperation*>(expr)) {
        return ExpressionOperation::tostring(oper);
    }
    else if (ExpressionNot* not_op = dynamic_cast<ExpressionNot*>(expr)) {
        return ExpressionNot::tostring(not_op);
    }
    else if (ExpressionPrior* prior = dynamic_cast<ExpressionPrior*>(expr)) {
        return ExpressionPrior::tostring(prior);
    }
    else if (Identifier* ident = dynamic_cast<Identifier*>(expr)) {
        return Identifier::tostring(ident);
    }
    else if (Literal* lit = dynamic_cast<Literal*>(expr)) {
        return Literal::tostring(lit);
    }
    else if (ExpressionCall* call = dynamic_cast<ExpressionCall*>(expr)) {
        return ExpressionCall::tostring(call);
    }
    else if (ExpressionUnary* un = dynamic_cast<ExpressionUnary*>(expr)) {
        return ExpressionUnary::tostring(un);
    }
    return "";
}