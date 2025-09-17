#include "define.hpp"
#include "grammar/clause/blocks.hpp"
#include "grammar/clause/declare.hpp"
#include "semantics/infos.hpp"
#include "semantics/sem_errors.hpp"
#include "semantics/table.hpp"
#include "statement.hpp"
#include "vartype.hpp"
#include <variant>
#include <vector>

using namespace sem;

gram::StmtDefine::StmtDefine(TokenContext& ctx)
    : Statement(ctx.tokens.consume_real_token().pos), params(), stmts() {
    parse(ctx);
}

void gram::StmtDefine::parse(TokenContext& ctx) {
    var = ctx.arena.alloc<VarDeclare>(ctx);
    // ( params )
    ctx.tokens.assert_token(TokenType::PAREN_L, "'('");
    ctx.tokens.consume_real_token();
    if (ctx.tokens.is_token(TokenType::IDENTIFIER)) {
        params.push_back(ctx.arena.alloc<VarDeclare>(ctx));
        while (ctx.tokens.is_token(TokenType::COMMA)) {
            ctx.tokens.consume_real_token();
            // must be param
            params.push_back(ctx.arena.alloc<VarDeclare>(ctx));
        }
    }
    ctx.tokens.assert_token(TokenType::PAREN_R, "'('");
    ctx.tokens.consume_real_token();

    // stmts
    stmts = Block::parse_variant(ctx);
}

void gram::StmtDefine::semanticize(SemanticContext& ctx) {
    // define scope info
    auto info = ctx.arena.alloc<FunctionInfo>(var, stmts);
    std::vector<SymbolInfo*> p_syms{this->params.size()};

    for (int i = 0; i < params.size(); i++) {
        // treat all parameters as template vars
        // then we will trial calls with different VarTypes
        p_syms.push_back(ctx.arena.alloc<SymbolInfo>(params[i], VarType::TEMPLATE));
    }
    info->params = std::move(p_syms);

    // try find same function
    auto& scope = ctx.table.current();
    auto funcs = scope->find_function(var->name, info->params.size());
    if (funcs) {
        // already defined function
        ctx.errors.error_duplicate_define(info);
        return;
    }

    // if fail, then is new func
    scope->declare_function(info);
    // we don't scope in and out since we need parameter specific types
    // we will do trials when this function is called
}

std::string gram::StmtDefine::tostring() {
    std::string out = "define " + var->tostring() + "(";
    for (int i = 0; i < params.size(); i++) {
        out += params[i]->tostring();
        if (i != params.size() - 1) {
            out += ", ";
        }
    }
    out += ")" + Block::tostring(stmts);
    return out;
}