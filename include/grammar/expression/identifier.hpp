#pragma once
#include "expression.hpp"
#include <vector>

namespace sem {
    struct SymbolInfo;
}

namespace gram {
    struct VarDeclare;
    struct Identifier : Expression {
        // first is this
        VarDeclare* var;
        // then get array index element (optional)
        std::vector<Expression*> array_tails;
        // then do member (optional)
        Identifier* member;
        // so we get
        // declared_var[2 + id][something_num].member_variable
        // as valid and represented by ExpressionIdentifier

        Identifier(TokenContext& ctx);

        void parse(TokenContext& ctx) override;
        VarType resolve(SemanticContext& ctx) override;
        bool assert_type(SemanticContext& ctx, VarType& var_type, VarType expected_type);

        [[nodiscard]] std::string tostring() override;
    };
} // namespace gram