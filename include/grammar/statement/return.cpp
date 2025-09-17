#include "return.hpp"
#include "grammar/expression/expression.hpp"
#include "semantics/sem_errors.hpp"
#include "semantics/table.hpp"
#include "statement.hpp"
#include <string>

using namespace sem;

gram::StmtReturn::StmtReturn(TokenContext& ctx) : Statement(ctx.tokens.consume_real_token().pos) {
    parse(ctx);
}

void gram::StmtReturn::parse(TokenContext& ctx) {
    if (!ctx.tokens.peek_real_token().has_value()) {
        return;
    }

    switch (ctx.tokens.peek_real_token().value().type) {
        case TokenType::IDENTIFIER:
        case TokenType::LITERAL_NUM:
        case TokenType::LITERAL_STRING:
        case TokenType::TRUE:
        case TokenType::FALSE:
        case TokenType::NOT:
        case TokenType::PAREN_L:
        case TokenType::PLUS:
        case TokenType::MINUS:
            expr = Expression::parse_variant(ctx);
        default:
            return;
    }
}
void gram::StmtReturn::semanticize(SemanticContext& ctx) {
    auto& scope = ctx.table.current();
    // find a valid return in all scope refs
    // should always find a scope
    BlockScope* cur = scope;
    while (cur) {
        switch (cur->type) {
            case ScopeType::PROGRAM:
            case ScopeType::CALL:
                if (expr) {
                    // if we have an expr, resolve it
                    auto type = expr->resolve(ctx);
                    // try to set return type
                    if (!cur->declare_return_type(type)) {
                        // if we can't track an error
                        ctx.errors.error_mismatch_expr(expr->pos, cur->return_type, type);
                    }
                }
                else {
                    // otherwise return val is none
                    VarType type = VarType::NONE;
                    if (!cur->declare_return_type(type)) {
                        ctx.errors.error_mismatch_expr(pos, cur->return_type, type);
                    }
                }
                cur->record_return(this);
                return;
            default:
                cur = cur->parent;
                break;
        }
    }
    // theoretically should never happen
    throw std::runtime_error("Didn't link 'return' statement to a valid scope.");
}

std::string gram::StmtReturn::tostring() {
    std::string out = "return";
    if (expr) {
        out += " " + expr->tostring();
    }
    return out;
}