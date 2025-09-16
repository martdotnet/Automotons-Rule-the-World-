#pragma once
#include "grammar/clause/blocks.hpp"
#include "grammar/clause/declare.hpp"
#include "hashing.hpp"
#include "unordered_map"
#include <string>
#include <variant>
#include <vector>

namespace sem {
    using namespace gram;

    enum class ScopeType {
        PROGRAM,
        CALL,
        FOR,
        FOREACH,
        IF,
        WHILE,
    };

    struct SymbolInfo {
        VarDeclare* var;
        VarType type;

        SymbolInfo(VarDeclare*& var, VarType type) : var(var), type(type) {}
        SymbolInfo(VarDeclare*& var) : var(var), type(VarType::UNKNOWN) {}
        SymbolInfo() : var(nullptr), type(VarType::UNKNOWN) {}

        bool operator==(SymbolInfo& other) const {
            return (this->type == other.type && this->var->name == other.var->name);
        }
    };

    struct TemplateFunctionInfo {
        std::vector<VarType> spec_types;
        VarType return_type;

        bool operator==(TemplateFunctionInfo& other) const {
            if (this->return_type != other.return_type) return false;
            if (this->spec_types.size() != other.spec_types.size()) return false;

            for (int i = 0; i < this->spec_types.size(); i++) {
                if (this->spec_types[i] != other.spec_types[i]) {
                    return false;
                }
            }
            return true;
        }
    };

    using TemplateHasher = hashing::VectorHashing<VarType, hashing::VarTypeHasher>;
    struct FunctionInfo {
        VarDeclare* var;
        std::vector<SymbolInfo*> params;
        std::unordered_map<std::vector<VarType>, TemplateFunctionInfo*, TemplateHasher> templates;
        std::variant<Block*, Line*> block;

        FunctionInfo(VarDeclare*& var, std::variant<Block*, Line*>& block)
            : var(var), block(block) {}

        bool operator==(FunctionInfo& other) const {
            return (this->params.size() == other.params.size() &&
                    this->var->name == other.var->name);
        }

        void declare_template(TemplateFunctionInfo*& info) {
            templates[info->spec_types] = info;
        }

        TemplateFunctionInfo* find_template(std::vector<VarType>& types) {
            auto iter = templates.find(types);
            if (iter != templates.end()) {
                return iter->second;
            }
            return nullptr;
        }
    };

    inline std::string scope_tostring(ScopeType type) {
        switch (type) {
            case ScopeType::PROGRAM:
                return "<program>";
            case ScopeType::CALL:
                return "function";
            case ScopeType::FOR:
                return "for";
            case ScopeType::FOREACH:
                return "foreach";
            case ScopeType::IF:
                return "if";
            case ScopeType::WHILE:
                return "while";
            default:
                return "unknown";
        }
    }
} // namespace sem