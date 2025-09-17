#include "expression.hpp"
#include "all.hpp"
#include "base.hpp"
#include "contexts.hpp"
#include "semantics/sem_errors.hpp"
#include <algorithm>
#include <stdexcept>

bool gram::Expression::assert_type(SemanticContext& ctx, VarType& var_type, VarType expected_type) {
    if (var_type.kind == expected_type.kind)
        return true;
    else if (var_type == VarType::Kind::UNKNOWN) {
        ctx.errors.error_unknown_expr(pos, var_type, expected_type);
        return false;
    }
    ctx.errors.error_mismatch_expr(pos, var_type, expected_type);
    return false;
}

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

gram::Expression* gram::Expression::parse_prior(TokenContext& ctx) {
    ctx.tokens.assert_has_token("Expected an expression");
    auto token = ctx.tokens.peek_real_token().value();

    if (token.type == TokenType::IDENTIFIER) {
        auto id = ctx.arena.alloc<Identifier>(ctx);
        // check if id holds a function
        if (ctx.tokens.peek_real_token().has_value() &&
            ctx.tokens.peek_real_token()->type == TokenType::PAREN_L) {
            return ctx.arena.alloc<ExpressionCall>(ctx, id);
        }
        return id;
    }

    switch (token.type) {
        case TokenType::LITERAL_NUM:
            return ctx.arena.alloc<Literal>(ctx, LiteralType::NUMBER);
        case TokenType::LITERAL_STRING:
            return ctx.arena.alloc<Literal>(ctx, LiteralType::STRING);
        case TokenType::TRUE:
        case TokenType::FALSE:
            return ctx.arena.alloc<Literal>(ctx, LiteralType::BOOL);
        case TokenType::NOT:
            return ctx.arena.alloc<ExpressionNot>(ctx);
        case TokenType::PAREN_L:
            return ctx.arena.alloc<ExpressionPrior>(ctx);
        case TokenType::PLUS:
        case TokenType::MINUS:
            return ctx.arena.alloc<ExpressionUnary>(ctx);
        default:
            ctx.tokens.token_error("Expected an expression");
    }
}

gram::Expression* gram::Expression::parse_variant(TokenContext& ctx) {
    // This is a array of possible jumps when we break out of an array
    Expression* last_of_order[static_cast<int>(OperatorOrder::COUNT)];
    std::fill_n(last_of_order, static_cast<int>(OperatorOrder::COUNT), nullptr);
    int last_order;

    // get first prior (required)
    auto first_prior = parse_prior(ctx);
    last_order = static_cast<int>(OperatorOrder::PRIOR);
    last_of_order[last_order] = first_prior;

    // we call this more than once
    auto append_expr = [&ctx, &last_of_order, &last_order](Expression* owner, Expression* prior,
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
                ctx.arena.alloc<gram::ExpressionOperation>(op, prior, exop->left, operation_pos);
            //
            exop->left = new_expr;
            last_order = static_cast<int>(order);
            last_of_order[last_order] = new_expr;
        }
        // just combine ops
        else {
            // owner order > order
            auto new_expr = ctx.arena.alloc<ExpressionOperation>(op, prior, owner, operation_pos);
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
        if (!ctx.tokens.peek_real_token().has_value()) {
            break;
        }
        auto op = get_operator(ctx.tokens.peek_real_token()->type);
        if (!op.has_value()) {
            break;
        }
        auto op_token = ctx.tokens.consume_real_token();
        // then another prior required after op
        auto cur_prior = parse_prior(ctx);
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