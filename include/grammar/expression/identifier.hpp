#pragma once
#include "../clause/declare.hpp"
#include "expression.hpp"
#include <vector>

namespace gram {
    struct Identifier : Expression {
        // first is this
        VarDeclare* decl;
        // then get array index element (optional)
        std::vector<Expression*> array_tails;
        // then do member (optional)
        Identifier* member;
        // so we get
        // declared_var[2 + id][something_num].member_variable
        // as valid and represented by Identifier

        Identifier(Arena&, Pipe<TokenData>&);
    };
} // namespace gram