#pragma once
#include "grammar/expression/excall.hpp"
#include "grammar/expression/identifier.hpp"
#include "grammar/program.hpp"
#include "grammar/statement/all.hpp"
#include "infos.hpp"
#include "sem_errors.hpp"
#include "table.hpp"
#include <variant>
#include <vector>

namespace sem {
    using namespace gram;
    class Semantics {
      private:
        Arena arena_;
        std::string file_;
        SemanticErrors tracker_;

        ScopeTable scope_table_;

        bool assert_type(SymbolInfo*, VarType);
        bool assert_type(Identifier*, VarType, VarType);
        bool assert_type(Position&, VarType, VarType);

        void define_scope(std::variant<Block*, Line*>&);
        void define_scope(std::vector<Statement*>&);
        void define_scope(Statement*&);
        //
        void trial_func(FunctionInfo*&);

        // scope mutators
        void analyze_let(StmtLet*&);
        void analyze_init(StmtInit*&);
        void analyze_define(StmtDefine*&);
        void analyze_for(StmtFor*&);
        void analyze_foreach(StmtForeach*&);
        void analyze_inc(StmtInc*&);
        void analyze_dec(StmtDec*&);

        // other scopers
        void analyze_if(StmtIf*&);
        void analyze_while(StmtWhile*&);

        // template function calls
        VarType analyze_call(ExpressionCall*&);

        // control scope
        void analyze_return(StmtReturn*&);
        void analyze_break(StmtBreak*&);
        void analyze_skip(StmtSkip*&);

        // expressions
        VarType resolve_type(Expression*);

      public:
        Semantics(std::string&, Program*);
    };
} // namespace sem