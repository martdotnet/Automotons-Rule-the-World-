#include "excall.hpp"
#include "contexts.hpp"
#include "grammar/clause/declare.hpp"
#include "identifier.hpp"
#include "pipe.hpp"
#include "semantics/sem_errors.hpp"

gram::ExpressionCall::ExpressionCall(TokenContext& ctx, Identifier* id)
    : Expression(OperatorOrder::PRIOR, id->pos), id(id) {
    parse(ctx);
}

void gram::ExpressionCall::parse(TokenContext& ctx) {
    // ( args )
    ctx.tokens.assert_token(TokenType::PAREN_L, "'('");
    ctx.tokens.consume_real_token();
    ctx.tokens.assert_has_token("Expected closing ) for arguments list");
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
            args.push_back(Expression::parse_variant(ctx));
            while (ctx.tokens.is_token(TokenType::COMMA)) {
                ctx.tokens.consume_real_token();
                // must be arg
                args.push_back(Expression::parse_variant(ctx));
            }
            break;
        default:
            break;
    }
    ctx.tokens.assert_token(TokenType::PAREN_R, "')'");
    ctx.tokens.consume_real_token();
}

VarType gram::ExpressionCall::resolve(SemanticContext& ctx) {
    auto& scope = ctx.table.current();
    // get func
    auto func = scope->find_function(id->var->name, args.size());
    if (!func) {
        // undefined function
        ctx.errors.error_undefined_define(this);
        return VarType::UNKNOWN;
    }

    // resolve call arg exprs
    std::vector<VarType> arg_types;
    arg_types.reserve(args.size());
    for (auto& arg : args) {
        arg_types.push_back(arg->resolve(ctx));
    }

    // try to find template function
    auto temp_func = func->find_template(arg_types);
    // if we found it, we don't need to run trial
    if (temp_func) {
        return temp_func->return_type;
    }

    // else we trial with types
    // we use call expression position as the uid
    auto block_scope = ctx.arena.alloc<sem::BlockScope>(sem::ScopeType::CALL, pos, scope);
    ctx.table.declare(block_scope);
    ctx.table.enter_scope(block_scope);
    for (int i = 0; i < arg_types.size(); i++) {
        // alloc var with function params and arg type
        auto var = ctx.arena.alloc<sem::SymbolInfo>(func->params[i]->var, arg_types[i]);
        // declare params
        block_scope->declare_variable(var);
    }
    // trial function
    Block::semanticize(ctx, func->block);
    ctx.table.exit_scope();

    // if there was no return statements
    if (block_scope->return_type == VarType::UNKNOWN) {
        // set return val to none
        block_scope->declare_return_type(VarType::NONE);
    }

    return block_scope->return_type;
}

std::string gram::ExpressionCall::tostring() {
    std::string out = id->tostring() + '(';
    if (args.size() > 0) {
        for (int i = 0; i < args.size() - 1; i++) {
            out += args[i]->tostring() + ", ";
        }
        out += args[args.size() - 1]->tostring();
    }
    out += ')';
    return out;
}