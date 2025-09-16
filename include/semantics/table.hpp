#pragma once
#include "grammar/statement/break.hpp"
#include "grammar/statement/return.hpp"
#include "grammar/statement/skip.hpp"
#include "hashing.hpp"
#include "infos.hpp"
#include "position.hpp"
#include <format>
#include <stack>
#include <stdexcept>
#include <unordered_map>
#include <utility>

namespace sem {
    using FunctionIdentifier = std::pair<std::string, int>;
    using FunctionHasher = hashing::TupleHashing<std::string, int>;
    using PositionHasher = hashing::PositionHasher;

    class BlockScope {
      protected:
        // contains
        std::unordered_map<FunctionIdentifier, FunctionInfo*, FunctionHasher> functions;
        std::unordered_map<std::string, SymbolInfo*> variables;

        // is controlled by
        std::unordered_map<Position, StmtReturn*, PositionHasher> returns;
        std::unordered_map<Position, StmtBreak*, PositionHasher> breaks;
        std::unordered_map<Position, StmtSkip*, PositionHasher> skips;

      public:
        VarType return_type;
        // has parent
        ScopeType type;
        // definition
        Position pos;
        BlockScope* parent;

        BlockScope(ScopeType&& type, Position& pos, BlockScope*& parent)
            : type(type), pos(pos), parent(parent), return_type(VarType::UNKNOWN) {}
        BlockScope()
            : pos(Position(0, 0)), parent(nullptr), type(ScopeType::PROGRAM),
              return_type(VarType::NONE) {}

        SymbolInfo* declare_variable(SymbolInfo*& info) {
            // see if we defined var in the current scope
            if (find_scope_variable(info->var->name)) return nullptr;
            // we declare since not found in current scope
            variables[info->var->name] = info;
            return info;
        }

        SymbolInfo* find_variable(std::string& name) {
            // current scope
            BlockScope* cur = this;
            while (cur) {
                // try to find in scope
                auto iter = cur->variables.find(name);
                if (iter != cur->variables.end()) {
                    // we found it
                    return iter->second;
                }
                // expand scope
                cur = cur->parent;
            }
            // we didn't find it
            return nullptr;
        }

        SymbolInfo* find_scope_variable(std::string& name) {
            auto ivar = variables.find(name);
            if (ivar != variables.end()) {
                return ivar->second;
            }
            return nullptr;
        }

        FunctionInfo* declare_function(FunctionInfo*& info) {
            auto found_function = find_function(info->var->name, info->params.size());
            if (found_function) return nullptr;

            auto pairing = std::make_pair(info->var->name, info->params.size());
            functions[pairing] = info;
            return info;
        }

        FunctionInfo* find_function(std::string& name, int paramc) {
            auto pairing = std::make_pair(name, paramc);
            // current scope
            const BlockScope* cur = this;
            while (cur) {
                auto iter = cur->functions.find(pairing);
                if (iter != cur->functions.end()) {
                    // we found it
                    return iter->second;
                }
                // expand scope
                cur = cur->parent;
            }
            // we didn't find it
            return nullptr;
        }

        bool declare_return_type(VarType type) {
            if (return_type != VarType::UNKNOWN && return_type != type) {
                return false;
            }
            return_type = type;
            return true;
        }

        StmtReturn*& record_return(StmtReturn*& ret) {
            if (return_type == VarType::UNKNOWN) {
                throw std::runtime_error("Tried to record a return statement but did not declare "
                                         "return type value first.");
            }

            returns[ret->pos] = ret;
            return ret;
        }

        StmtReturn* find_return(Position& pos) {
            // try to find in scope
            auto iter = returns.find(pos);
            if (iter != returns.end()) {
                // we found it
                return iter->second;
            }
            return nullptr;
        }

        StmtBreak*& record_break(StmtBreak*& brk) {
            breaks[brk->pos] = brk;
            return brk;
        }

        StmtBreak* find_break(Position& pos) {
            // try to find in scope
            auto iter = breaks.find(pos);
            if (iter != breaks.end()) {
                // we found it
                return iter->second;
            }
            return nullptr;
        }

        StmtSkip*& record_skip(StmtSkip*& skip) {
            skips[skip->pos] = skip;
            return skip;
        }

        StmtSkip* find_skip(Position& pos) {
            // try to find in scope
            auto iter = skips.find(pos);
            if (iter != skips.end()) {
                // we found it
                return iter->second;
            }
            return nullptr;
        }
    };

    class ScopeTable {
      protected:
        // Each scope is uniquely identified by its source position.
        // (0,0) is the root program scope and always exists.
        std::unordered_map<Position, BlockScope*, PositionHasher> scopes;

        // for going through the program scopes
        std::stack<BlockScope*> scope_stack;

      public:
        ScopeTable(Arena& allocator) {
            // allocate program scope
            auto prog_scope = allocator.alloc<BlockScope>();
            scopes[prog_scope->pos] = prog_scope;
            // add to stack
            scope_stack.push(prog_scope);
        }

        BlockScope* find(const Position& key) {
            // try to find scope
            auto iter = scopes.find(key);
            if (iter != scopes.end()) {
                // we got it
                return iter->second;
            }
            // no such scope
            return nullptr;
        }

        void declare(BlockScope*& scope) {
            scopes[scope->pos] = scope;
        }

        BlockScope*& reset_scope() {
            // empty stack
            while (scope_stack.size() > 0) {
                scope_stack.pop();
            }
            // push program scope into stack
            auto first_pos = Position(0, 0);
            scope_stack.push(find(first_pos));
            return scope_stack.top();
        }

        BlockScope*& enter_scope(Position& pos) {
            auto new_scope = find(pos);
            if (!new_scope) {
                throw std::runtime_error(std::format("No scope allocated at position ({})", pos));
            }
            scope_stack.push(new_scope);
            return scope_stack.top();
        }

        BlockScope*& enter_scope(BlockScope*& scope) {
            scope_stack.push(scope);
            return scope_stack.top();
        }

        BlockScope*& exit_scope() {
            if (scope_stack.size() == 1) {
                throw std::runtime_error("Root scope is mandatory and never popped.");
            }

            scope_stack.pop();
            return scope_stack.top();
        }

        BlockScope*& current() {
            return scope_stack.top();
        }
    };

} // namespace sem