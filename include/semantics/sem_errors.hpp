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

        /// errors
        void error_undefined_id(std::string& file, SymbolInfo*& id) {
            push_error(
                {file, id->var->pos, sem_error_tostring(ErrorType::UNDEFINED_SYMBOL),
                 std::format("Identifier '{}' is used but not initialized.", id->var->name)});
        }

        void error_undefined_id(std::string& file, Identifier*& id) {
            push_error({file, id->pos, sem_error_tostring(ErrorType::UNDEFINED_SYMBOL),
                        std::format("Identifier '{}' is used but not initialized.",
                                    Identifier::tostring(id))});
        }

        void error_mismatch_id(std::string& file, SymbolInfo*& id, VarType& expected) {
            push_error(
                {file, id->var->pos, sem_error_tostring(ErrorType::TYPE_MISMATCH),
                 std::format("Expected expression type '{}' but resolved Identifier '{}' to '{}'.",
                             VarType::tostring(expected), id->var->name,
                             VarType::tostring(id->type))});
        }

        void error_mismatch_id(std::string& file, Identifier*& id, VarType& expected,
                               VarType& result) {
            push_error(
                {file, id->pos, sem_error_tostring(ErrorType::TYPE_MISMATCH),
                 std::format("Expected expression type '{}' but resolved Identifier '{}' to '{}'.",
                             VarType::tostring(expected), Identifier::tostring(id),
                             VarType::tostring(result))});
        }

        void error_unknown_expr(std::string& file, Position& pos, VarType& type, VarType& result) {
            push_error({file, pos, sem_warn_tostring(WarningType::UNKNOWN_EXPRESSION),
                        std::format("Resolved expression type to 'unknown'. The expression "
                                    "contains a value that is unknown.")});
        }

        void error_mismatch_expr(std::string& file, Position& pos, VarType& type, VarType& result) {
            push_error(
                {file, pos, sem_error_tostring(ErrorType::TYPE_MISMATCH),
                 std::format("Expected expression type '{}' but resolved expression to '{}'.",
                             VarType::tostring(type), VarType::tostring(result))});
        }

        void error_invalid_operation(std::string& file, Position& pos, std::string&& op_str,
                                     VarType& try_type) {
            push_error({file, pos, sem_error_tostring(ErrorType::INVALID_OPERATION),
                        std::format("Cannot do operation '{}' on type '{}'.", op_str,
                                    VarType::tostring(try_type))});
        }

        void error_invalid_operation(std::string& file, Position& pos, std::string&& op_str,
                                     VarType& first, VarType& second) {
            push_error({file, pos, sem_error_tostring(ErrorType::INVALID_OPERATION),
                        std::format("Cannot do operation '{}' on types '{}' and '{}'.", op_str,
                                    VarType::tostring(first), VarType::tostring(second))});
        }

        void error_undefined_define(std::string& file, ExpressionCall*& caller) {
            push_error(
                {file, caller->pos, sem_error_tostring(ErrorType::UNDEFINED_SYMBOL),
                 std::format("Could not find reference to function '{}' with arguments size [{}].",
                             caller->id->var->name, caller->args.size())});
        }

        void error_duplicate_define(std::string& file, FunctionInfo*& def) {
            push_error({file, def->var->pos, sem_error_tostring(ErrorType::DUPLICATE_DECLARATION),
                        std::format("Function '{}' with arguments size [{}] is already defined.",
                                    def->var->name, def->params.size())});
        }

        void error_duplicate_var(std::string& file, SymbolInfo*& declared, VarDeclare*& new_var) {
            push_error(
                {file, new_var->pos, sem_error_tostring(ErrorType::DUPLICATE_DECLARATION),
                 std::format(
                     "Cannot declare variable '{}' twice. Variable '{}' is first seen at ({}).",
                     declared->var->name, declared->var->name, declared->var->pos)});
        }

        void error_invalid_break(std::string& file, BlockScope*& scope, StmtBreak*& brk) {
            push_error({file, brk->pos, sem_error_tostring(ErrorType::INVALID_CONTROL),
                        std::format("Cannot perform control 'break' in scope type '{}'.",
                                    scope_tostring(scope->type))});
        }

        void error_invalid_skip(std::string& file, BlockScope*& scope, StmtSkip*& skip) {
            push_error({file, skip->pos, sem_error_tostring(ErrorType::INVALID_CONTROL),
                        std::format("Cannot perform control 'skip' in a non-loop scope.",
                                    scope_tostring(scope->type))});
        }

        void error_undefined_array_access(std::string& file, Identifier*& id,
                                          Expression*& error_arr) {
            push_error({file, error_arr->pos, sem_error_tostring(ErrorType::UNDEFINED_OPERATION),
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