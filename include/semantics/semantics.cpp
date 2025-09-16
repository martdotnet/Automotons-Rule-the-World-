#include "semantics.hpp"
#include "grammar/expression/all.hpp"
#include "infos.hpp"
#include "table.hpp"
#include <limits.h>
#include <stdexcept>
#include <string>
#include <utility>

using namespace sem;

bool Semantics::assert_type(SymbolInfo* id, VarType result) {
    if (id->type == result)
        return true;
    else if (id->type == VarType::Kind::UNKNOWN) {
        tracker_.error_undefined_id(file_, id);
        return false;
    }
    tracker_.error_mismatch_id(file_, id, result);
    return false;
}

// TODO: Delete this for assert_type(SymbolInfo*, VarType)
bool Semantics::assert_type(Identifier* id, VarType type, VarType result) {
    if (type == result)
        return true;
    else if (type == VarType::Kind::UNKNOWN) {
        tracker_.error_undefined_id(file_, id);
        return false;
    }
    tracker_.error_mismatch_id(file_, id, type, result);
    return false;
}

bool Semantics::assert_type(Position& pos, VarType type, VarType result) {
    if (type == result)
        return true;
    else if (type == VarType::Kind::UNKNOWN) {
        tracker_.error_unknown_expr(file_, pos, type, result);
        return true;
    }
    else {
        tracker_.error_mismatch_expr(file_, pos, type, result);
    }
    return true;
}

void Semantics::define_scope(std::variant<Block*, Line*>& blockline) {
    struct {
        Semantics* sem;
        void operator()(Block* b) {
            sem->define_scope(b->stmts);
        }
        void operator()(Line* l) {
            sem->define_scope(l->stmt);
        }
    } visitor;
    visitor.sem = this;

    std::visit(visitor, blockline);
}

void Semantics::define_scope(std::vector<Statement*>& block) {
    for (auto& stmt : block) {
        define_scope(stmt);
    }
}

void Semantics::define_scope(Statement*& stmt) {
    // match stmt type
    if (auto stmt_define = dynamic_cast<StmtDefine*>(stmt)) {
        analyze_define(stmt_define);
    }
    else if (auto stmt_foreach = dynamic_cast<StmtForeach*>(stmt)) {
        analyze_foreach(stmt_foreach);
    }
    else if (auto stmt_let = dynamic_cast<StmtLet*>(stmt)) {
        analyze_let(stmt_let);
    }
    else if (auto stmt_for = dynamic_cast<StmtFor*>(stmt)) {
        analyze_for(stmt_for);
    }
    else if (auto stmt_if = dynamic_cast<StmtIf*>(stmt)) {
        analyze_if(stmt_if);
    }
    else if (auto stmt_while = dynamic_cast<StmtWhile*>(stmt)) {
        analyze_while(stmt_while);
    }
    else if (auto stmt_init = dynamic_cast<StmtInit*>(stmt)) {
        analyze_init(stmt_init);
    }
    else if (StmtInc* stmt_inc = dynamic_cast<StmtInc*>(stmt)) {
        analyze_inc(stmt_inc);
    }
    else if (StmtDec* stmt_dec = dynamic_cast<StmtDec*>(stmt)) {
        analyze_dec(stmt_dec);
    }
    else if (StmtCall* stmt_call = dynamic_cast<StmtCall*>(stmt)) {
        analyze_call(stmt_call->call);
    }
    else if (StmtReturn* stmt_return = dynamic_cast<StmtReturn*>(stmt)) {
        analyze_return(stmt_return);
    }
    else if (StmtBreak* stmt_break = dynamic_cast<StmtBreak*>(stmt)) {
        analyze_break(stmt_break);
    }
    else if (StmtSkip* stmt_skip = dynamic_cast<StmtSkip*>(stmt)) {
        analyze_skip(stmt_skip);
    }
}

void Semantics::analyze_let(StmtLet*& let) {
    // get scope
    auto& scope = scope_table_.current();
    // make symbol info
    auto info = arena_.alloc<SymbolInfo>(let->var);
    // parse expr type if there
    if (let->expr != nullptr) {
        auto expr_type = resolve_type(let->expr);
        info->type = expr_type;
    }
    // declare var
    auto var = scope->declare_variable(info);
    // if we get a nullptr
    if (!var) {
        // record error
        auto declared = scope->find_variable(info->var->name);
        tracker_.error_duplicate_var(file_, declared, info->var);
    }
}

void Semantics::analyze_init(StmtInit*& init) {
    // get scope
    auto& scope = scope_table_.current();

    // find var
    auto var = scope->find_variable(init->id->var->name);
    if (!var) {
        tracker_.error_undefined_id(file_, init->id);
        return;
    }
    // get expression type
    auto res = resolve_type(init->expr);
    if (var->type == VarType::UNKNOWN) {
        // if decl is unknown, it is not initialized yet
        // so this init statement will share its type
        var->type = res;
    }
    else if (var->type != res) {
        tracker_.error_mismatch_id(file_, init->id, var->type, res);
    }
}

void Semantics::analyze_define(StmtDefine*& def) {
    // define scope info
    auto info = arena_.alloc<FunctionInfo>(def->var, def->stmts);
    std::vector<SymbolInfo*> params{def->params.size()};

    for (int i = 0; i < def->params.size(); i++) {
        // treat all parameters as template vars
        // then we will trial calls with different VarTypes
        params.push_back(arena_.alloc<SymbolInfo>(def->params[i], VarType::TEMPLATE));
    }
    info->params = std::move(params);

    // try find same function
    auto& scope = scope_table_.current();
    auto funcs = scope->find_function(def->var->name, info->params.size());
    if (funcs) {
        // already defined function
        tracker_.error_duplicate_define(file_, info);
        return;
    }

    // if fail, then is new func
    scope->declare_function(info);
    // we don't scope in and out since we need parameter specific types
    // we will do trials when this function is called
}

void Semantics::analyze_for(StmtFor*& _for) {
    struct {
        Semantics* sem;
        void operator()(ForHeaderC*& c) {
            // do init statement
            std::visit([&](Statement* s) { return sem->define_scope(s); }, c->init);
            // check if expr is boolean
            auto expr_type = sem->resolve_type(c->expr);
            sem->assert_type(c->expr->pos, VarType::BOOL, expr_type);
            // do end statment
            std::visit([&](Statement* s) { return sem->define_scope(s); }, c->end);
        }
        void operator()(ForHeaderSimple*& sim) {
            // do init
            std::visit([&](Statement* s) { return sem->define_scope(s); }, sim->init);
            // assert to 'expr' to be a num
            auto expr_type = sem->resolve_type(sim->expr);
            // TODO: allow implementation for expr_type to be 'string' if var is 'string'
            sem->assert_type(sim->expr->pos, VarType::NUM, expr_type);
        }
    } header_visitor;
    header_visitor.sem = this;

    // get current scope
    auto parent_scope = scope_table_.current();
    // allocate for loop scope
    auto block_scope = arena_.alloc<BlockScope>(ScopeType::FOR, _for->pos, parent_scope);
    // share scope to scope table
    scope_table_.declare(block_scope);
    scope_table_.enter_scope(block_scope);

    // do header after since header declares vars
    std::visit(header_visitor, _for->header);
    define_scope(_for->stmts);
    scope_table_.exit_scope();
}

void Semantics::analyze_foreach(StmtForeach*& _foreach) {
    // get current scope
    auto& scope = scope_table_.current();

    // check if list is a variable
    auto list_var = scope->find_variable(_foreach->id->var->name);
    if (!list_var) {
        tracker_.error_undefined_id(file_, _foreach->id);
        return;
    }

    // get type of variable
    auto id_type = resolve_type(_foreach->id);
    assert_type(list_var, VarType::ARRAY);

    // assert underlying type is something
    if (list_var->type.underlying_type == nullptr) {
        tracker_.error_undefined_id(file_, _foreach->id);
        return;
    }

    // we just started scope, so there is no previous iter var name
    auto block_scope = arena_.alloc<BlockScope>(ScopeType::FOREACH, _foreach->pos, scope);
    scope_table_.declare(block_scope);
    scope_table_.enter_scope(block_scope);

    // add var to symbol table
    auto var_info = arena_.alloc<SymbolInfo>(_foreach->var, *id_type.underlying_type);
    block_scope->declare_variable(var_info);

    // do statements
    define_scope(_foreach->stmts);
    // scope out
    scope_table_.exit_scope();
}

void Semantics::analyze_inc(StmtInc*& inc) {
    auto& scope = scope_table_.current();
    // check var is declared
    auto var = scope->find_variable(inc->id->var->name);
    if (!var) {
        tracker_.error_undefined_id(file_, inc->id);
        return;
    }

    // check if vartype is num, if not will give error
    if (!assert_type(inc->pos, var->type, VarType::NUM)) {
        return;
    }
    else if (!inc->expr) {
        return;
    }

    // if we have an expression
    if (inc->expr) {
        // check expr is num
        auto expr_type = resolve_type(inc->expr);
        if (expr_type == VarType::NUM) return;
        // if not, invalid op
        tracker_.error_invalid_operation(file_, inc->pos, "inc", var->type);
    }
}

void Semantics::analyze_dec(StmtDec*& dec) {
    /// literally the same as 'inc' just 'dec'
    auto& scope = scope_table_.current();
    // check var is declared
    auto var = scope->find_variable(dec->id->var->name);
    if (!var) {
        tracker_.error_undefined_id(file_, dec->id);
        return;
    }

    // check if vartype is num, if not will give error
    if (!assert_type(dec->pos, var->type, VarType::NUM)) {
        return;
    }
    else if (!dec->expr) {
        return;
    }

    // if we have an expression
    if (dec->expr) {
        // check expr is num
        auto expr_type = resolve_type(dec->expr);
        if (expr_type == VarType::NUM) return;
        // if not, invalid op
        tracker_.error_invalid_operation(file_, dec->pos, "dec", var->type);
    }
}

void Semantics::analyze_if(StmtIf*& _if) {
    auto& scope = scope_table_.current();
    // check expr is boolean
    auto res = resolve_type(_if->expr);
    assert_type(_if->expr->pos, VarType::BOOL, res);
    // alloc scope and define
    auto if_scope = arena_.alloc<BlockScope>(ScopeType::IF, _if->pos, scope);
    scope_table_.declare(if_scope);
    // do scope statements
    scope_table_.enter_scope(if_scope);
    define_scope(_if->stmts);
    scope_table_.exit_scope();

    // else ifs
    for (auto& elif : _if->elifs) {
        // same as 'if'
        // check expr is boolean
        auto res = resolve_type(elif->expr);
        assert_type(elif->expr->pos, VarType::BOOL, res);
        // alloc scope and define
        auto elif_scope = arena_.alloc<BlockScope>(ScopeType::IF, elif->pos, scope);
        scope_table_.declare(elif_scope);
        // do scope statements
        scope_table_.enter_scope(elif_scope);
        define_scope(elif->stmts);
        scope_table_.exit_scope();
    }
    // else
    if (_if->p_else) {
        // same minus expr check
        // alloc scope and define
        auto else_scope = arena_.alloc<BlockScope>(ScopeType::IF, _if->p_else->pos, scope);
        scope_table_.declare(else_scope);
        // do scope statements
        scope_table_.enter_scope(else_scope);
        define_scope(_if->p_else->stmts);
        scope_table_.exit_scope();
    }
}

void Semantics::analyze_while(StmtWhile*& _while) {
    // assert expr is boolean
    auto ex = resolve_type(_while->expr);
    if (!assert_type(_while->expr->pos, VarType::BOOL, ex)) return;

    // do scope
    auto while_scope =
        arena_.alloc<BlockScope>(ScopeType::WHILE, _while->pos, scope_table_.current());
    scope_table_.enter_scope(while_scope);
    define_scope(_while->stmts);
    scope_table_.exit_scope();
}

VarType Semantics::analyze_call(ExpressionCall*& call) {
    auto& scope = scope_table_.current();
    // get func
    auto func = scope->find_function(call->id->var->name, call->args.size());
    if (!func) {
        // undefined function
        tracker_.error_undefined_define(file_, call);
        return VarType::UNKNOWN;
    }

    // resolve call arg exprs
    std::vector<VarType> arg_types;
    arg_types.reserve(call->args.size());
    for (auto& arg : call->args) {
        arg_types.push_back(resolve_type(arg));
    }

    // try to find template function
    auto temp_func = func->find_template(arg_types);
    // if we found it, we don't need to run trial
    if (temp_func) {
        return temp_func->return_type;
    }

    // else we trial with types
    // we use call expression position as the uid
    auto block_scope = arena_.alloc<BlockScope>(ScopeType::CALL, call->pos, scope);
    scope_table_.declare(block_scope);
    scope_table_.enter_scope(block_scope);
    for (int i = 0; i < arg_types.size(); i++) {
        // alloc var with function params and arg type
        auto var = arena_.alloc<SymbolInfo>(func->params[i]->var, arg_types[i]);
        // declare params
        block_scope->declare_variable(var);
    }
    // trial function
    define_scope(func->block);
    scope_table_.exit_scope();

    // if there was no return statements
    if (block_scope->return_type == VarType::UNKNOWN) {
        // set return val to none
        block_scope->declare_return_type(VarType::NONE);
    }

    return block_scope->return_type;
}

void Semantics::analyze_break(StmtBreak*& stmt) {
    auto& scope = scope_table_.current();
    // try to find a valid break in all scope refs
    BlockScope* cur = scope;
    while (cur) {
        switch (cur->type) {
            case ScopeType::FOR:
            case ScopeType::FOREACH:
            case ScopeType::WHILE:
                cur->record_break(stmt);
                return;
            default:
                cur = cur->parent;
                break;
        }
    }
    tracker_.error_invalid_break(file_, scope, stmt);
}

void Semantics::analyze_skip(StmtSkip*& stmt) {
    auto& scope = scope_table_.current();
    // try to find a valid skip in all scope refs
    BlockScope* cur = scope;
    while (cur) {
        switch (cur->type) {
            case ScopeType::FOR:
            case ScopeType::FOREACH:
            case ScopeType::WHILE:
                cur->record_skip(stmt);
                return;
            default:
                cur = cur->parent;
                break;
        }
    }
    tracker_.error_invalid_skip(file_, scope, stmt);
}

void Semantics::analyze_return(StmtReturn*& stmt) {
    auto& scope = scope_table_.current();
    // find a valid return in all scope refs
    // should always find a scope
    BlockScope* cur = scope;
    while (cur) {
        switch (cur->type) {
            case ScopeType::PROGRAM:
            case ScopeType::CALL:
                if (stmt->expr) {
                    // if we have an expr, resolve it
                    auto type = resolve_type(stmt->expr);
                    // try to set return type
                    if (!cur->declare_return_type(type)) {
                        // if we can't track an error
                        tracker_.error_mismatch_expr(file_, stmt->expr->pos, cur->return_type,
                                                     type);
                    }
                }
                else {
                    // otherwise return val is none
                    VarType type = VarType::NONE;
                    if (!cur->declare_return_type(type)) {
                        tracker_.error_mismatch_expr(file_, stmt->pos, cur->return_type, type);
                    }
                }
                cur->record_return(stmt);
                return;
            default:
                cur = cur->parent;
                break;
        }
    }
    throw std::runtime_error("Didn't link 'return' statement to a valid scope.");
}

VarType Semantics::resolve_type(Expression* expr) {
    if (auto lit = dynamic_cast<Literal*>(expr)) {
        return static_cast<VarType::Kind>(lit->type);
    }
    else if (auto id = dynamic_cast<Identifier*>(expr)) {
        auto& scope = scope_table_.current();
        auto act_var = scope->find_variable(id->var->name);
        if (!act_var) {
            tracker_.error_undefined_id(file_, id);
            return VarType::UNKNOWN;
        }
        // var is declared
        VarType final_type = act_var->type;
        // if id uses array []
        if (id->array_tails.size() > 0) {
            // must be array
            assert_type(id->pos, VarType::ARRAY, act_var->type.kind);
            // get underlying type
            for (int i = 0; i < id->array_tails.size(); i++) {
                if (final_type.underlying_type == nullptr) {
                    tracker_.error_undefined_array_access(file_, id, id->array_tails[i]);
                    return VarType::UNKNOWN;
                }
                final_type = *final_type.underlying_type;
            }
        }
        // get member
        if (id->member) {
            // assert current as datatype
            assert_type(id->pos, VarType::DATA, final_type.kind);
            // TODO: find datatype
            final_type = resolve_type(id->member);
        }

        return final_type;
    }
    else if (auto operation = dynamic_cast<ExpressionOperation*>(expr)) {
        VarType res_left = resolve_type(operation->left);
        VarType res_right = resolve_type(operation->right);

        switch (operation->order) {
            case OperatorOrder::OR:
            case OperatorOrder::AND:
                assert_type(operation->pos, VarType::BOOL, res_left);
                assert_type(operation->pos, VarType::BOOL, res_right);
                return VarType::BOOL;

            case OperatorOrder::COMP:
                // ensure types match
                assert_type(operation->pos, res_left, res_right);
                // resolves to a boolean
                return VarType::BOOL;

            case OperatorOrder::ADDITIVE:
                switch (res_left.kind) {
                    // valid types with + and - operations
                    case VarType::NUM:
                    case VarType::STRING:
                    case VarType::ARRAY:
                        assert_type(operation->pos, res_left, res_right);
                        return res_left;
                    // invalid op
                    default:
                        tracker_.error_invalid_operation(file_, operation->pos,
                                                         op_tostring(operation->operation),
                                                         res_left, res_right);
                        return VarType::UNKNOWN;
                }
                break;
            case OperatorOrder::MULTIPLICATIVE:
                switch (res_left.kind) {
                    case VarType::NUM:
                        assert_type(operation->pos, VarType::NUM, res_right);
                        return VarType::NUM;
                    default:
                        tracker_.error_invalid_operation(file_, operation->pos,
                                                         op_tostring(operation->operation),
                                                         res_left, res_right);
                        return VarType::UNKNOWN;
                }
                break;
            // should not ever go to the cases below
            case gram::OperatorOrder::PRIOR:
            case gram::OperatorOrder::COUNT:
                return VarType::UNKNOWN;
        }
    }
    else if (auto prior = dynamic_cast<ExpressionPrior*>(expr)) {
        return resolve_type(prior->expr);
    }
    else if (auto call = dynamic_cast<ExpressionCall*>(expr)) {
        return analyze_call(call);
    }
    else if (auto inv = dynamic_cast<ExpressionNot*>(expr)) {
        auto expr_type = resolve_type(inv->expr);
        assert_type(inv->expr->pos, expr_type, VarType::BOOL);
        // even if the expr returns an error, we know they wanted a boolean there
        return VarType::BOOL;
    }
    else if (auto unary = dynamic_cast<ExpressionUnary*>(expr)) {
        auto unary_expr_type = resolve_type(unary->expr);
        switch (unary_expr_type.kind) {
            case VarType::NUM:
                return VarType::NUM;
            default:
                tracker_.error_invalid_operation(file_, unary->expr->pos, op_tostring(unary->op),
                                                 unary_expr_type);
                return VarType::UNKNOWN;
        }
    }
    return VarType::UNKNOWN;
}

Semantics::Semantics(std::string& file, Program* prog)
    : arena_(), file_(file), scope_table_(arena_) {
    define_scope(prog->stmts);
}