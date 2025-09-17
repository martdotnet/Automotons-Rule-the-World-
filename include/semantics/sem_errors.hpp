#pragma once
#include "error_tracker.hpp"
#include "grammar/expression/excall.hpp"
#include "grammar/expression/identifier.hpp"
#include "infos.hpp"
#include "table.hpp"
#include <string>
#include <vector>

namespace sem {
    using namespace gram;
    class SemanticErrors : private ErrorTrackerBase {
      public:
        /// semantic error and warning types
        enum class ErrorType {
            UNDEFINED_SYMBOL,
            UNDEFINED_OPERATION,
            TYPE_MISMATCH,
            INVALID_CALL,
            INVALID_CONTROL,
            INVALID_OPERATION,
            DUPLICATE_DECLARATION,
        };

        enum class WarningType {
            UNKNOWN_EXPRESSION,
        };

        SemanticErrors(std::string& file) : ErrorTrackerBase(file) {}
        SemanticErrors() = delete;

        /// errors
        void error_undefined_id(SymbolInfo*& id) {
            push_error(
                {id->var->pos, sem_error_tostring(ErrorType::UNDEFINED_SYMBOL),
                 std::format("Identifier '{}' is used but not initialized.", id->var->name)});
        }

        void error_undefined_id(Identifier* id) {
            push_error(
                {id->pos, sem_error_tostring(ErrorType::UNDEFINED_SYMBOL),
                 std::format("Identifier '{}' is used but not initialized.", id->tostring())});
        }

        void error_mismatch_id(SymbolInfo*& id, VarType& expected) {
            push_error(
                {id->var->pos, sem_error_tostring(ErrorType::TYPE_MISMATCH),
                 std::format("Expected expression type '{}' but resolved Identifier '{}' to '{}'.",
                             VarType::tostring(expected), id->var->name,
                             VarType::tostring(id->type))});
        }

        void error_mismatch_id(Identifier* id, VarType& expected, VarType& result) {
            push_error(
                {id->pos, sem_error_tostring(ErrorType::TYPE_MISMATCH),
                 std::format("Expected expression type '{}' but resolved Identifier '{}' to '{}'.",
                             VarType::tostring(expected), id->tostring(),
                             VarType::tostring(result))});
        }

        void error_unknown_expr(Position& pos, VarType expected, VarType& result) {
            push_error({pos, sem_warn_tostring(WarningType::UNKNOWN_EXPRESSION),
                        std::format(
                            "Resolved expression type to '{}' while expecting '{}'. The expression "
                            "contains a value that is unknown.",
                            VarType::tostring(result), VarType::tostring(expected))});
        }

        void error_mismatch_expr(Position& pos, VarType expected, VarType& result) {
            push_error(
                {pos, sem_error_tostring(ErrorType::TYPE_MISMATCH),
                 std::format("Expected expression type '{}' but resolved expression to '{}'.",
                             VarType::tostring(expected), VarType::tostring(result))});
        }

        void error_invalid_operation(Position& pos, std::string&& op_str, VarType& try_type) {
            push_error({pos, sem_error_tostring(ErrorType::INVALID_OPERATION),
                        std::format("Cannot do operation '{}' on type '{}'.", op_str,
                                    VarType::tostring(try_type))});
        }

        void error_invalid_operation(Position& pos, std::string&& op_str, VarType& first,
                                     VarType& second) {
            push_error({pos, sem_error_tostring(ErrorType::INVALID_OPERATION),
                        std::format("Cannot do operation '{}' on types '{}' and '{}'.", op_str,
                                    VarType::tostring(first), VarType::tostring(second))});
        }

        void error_undefined_define(ExpressionCall* caller) {
            push_error(
                {caller->pos, sem_error_tostring(ErrorType::UNDEFINED_SYMBOL),
                 std::format("Could not find reference to function '{}' with arguments size [{}].",
                             caller->id->var->name, caller->args.size())});
        }

        void error_duplicate_define(FunctionInfo*& def) {
            push_error({def->var->pos, sem_error_tostring(ErrorType::DUPLICATE_DECLARATION),
                        std::format("Function '{}' with arguments size [{}] is already defined.",
                                    def->var->name, def->params.size())});
        }

        void error_duplicate_var(SymbolInfo*& declared, VarDeclare*& new_var) {
            push_error(
                {new_var->pos, sem_error_tostring(ErrorType::DUPLICATE_DECLARATION),
                 std::format(
                     "Cannot declare variable '{}' twice. Variable '{}' is first seen at ({}).",
                     declared->var->name, declared->var->name, declared->var->pos)});
        }

        void error_invalid_break(BlockScope*& scope, StmtBreak* brk) {
            push_error({brk->pos, sem_error_tostring(ErrorType::INVALID_CONTROL),
                        std::format("Cannot perform control 'break' in scope type '{}'.",
                                    scope_tostring(scope->type))});
        }

        void error_invalid_skip(BlockScope*& scope, StmtSkip* skip) {
            push_error({skip->pos, sem_error_tostring(ErrorType::INVALID_CONTROL),
                        std::format("Cannot perform control 'skip' in a non-loop scope.",
                                    scope_tostring(scope->type))});
        }

        void error_undefined_array_access(Identifier* id, Expression*& error_arr) {
            push_error({error_arr->pos, sem_error_tostring(ErrorType::UNDEFINED_OPERATION),
                        std::format("In array belonging to var '{}', '[]' operation resolved to "
                                    "expression type 'null'.",
                                    id->var->name)});
        }

        /// warnings

      private:
        // tostrings
        static std::string sem_error_tostring(ErrorType type) {
            switch (type) {
                case ErrorType::UNDEFINED_SYMBOL:
                    return "Undefined Symbol";
                case ErrorType::TYPE_MISMATCH:
                    return "Type Mismatch";
                case ErrorType::INVALID_CALL:
                    return "Invalid Call";
                case ErrorType::INVALID_OPERATION:
                    return "Invalid Operation";
                case ErrorType::DUPLICATE_DECLARATION:
                    return "Duplicate Declaration";
                case ErrorType::INVALID_CONTROL:
                    return "Invalid Control";
                case ErrorType::UNDEFINED_OPERATION:
                    return "Undefined Operation";
            }
            return "Undefined Error";
        }

        static std::string sem_warn_tostring(WarningType type) {
            switch (type) {
                case WarningType::UNKNOWN_EXPRESSION:
                    return "Unknown Expression";
            }
            return "Undefined Warning";
        }
    };
} // namespace sem