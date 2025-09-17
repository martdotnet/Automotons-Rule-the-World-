#include "identifier.hpp"
#include "contexts.hpp"
#include "grammar/clause/declare.hpp"
#include "semantics/infos.hpp"
#include "semantics/sem_errors.hpp"
#include "semantics/table.hpp"

gram::Identifier::Identifier(TokenContext& ctx)
    : Expression(OperatorOrder::PRIOR, ctx.tokens.peek_real_token()->pos), array_tails(),
      member(nullptr) {
    parse(ctx);
}

void gram::Identifier::parse(TokenContext& ctx) {
    // parses identifier
    var = ctx.arena.alloc<VarDeclare>(ctx);
    // parse array_tails
    while (ctx.tokens.is_token(TokenType::BRACK_L)) {
        ctx.tokens.consume_real_token();
        array_tails.push_back(Expression::parse_variant(ctx));
        ctx.tokens.assert_token(TokenType::BRACK_R, "']' to end array indexer");
        ctx.tokens.consume_real_token();
    }
    // parse member
    if (ctx.tokens.is_token(TokenType::PERIOD)) {
        ctx.tokens.consume_real_token();
        member = ctx.arena.alloc<Identifier>(ctx);
    }
}

VarType gram::Identifier::resolve(SemanticContext& ctx) {
    auto& scope = ctx.table.current();
    auto act_var = scope->find_variable(var->name);
    if (!act_var) {
        ctx.errors.error_undefined_id(this);
        return VarType::UNKNOWN;
    }
    // var is declared
    VarType final_type = act_var->type;
    // if id uses array []
    if (array_tails.size() > 0) {
        // must be array
        assert_type(ctx, final_type, VarType::ARRAY);
        // get underlying type
        for (int i = 0; i < array_tails.size(); i++) {
            if (final_type.underlying_type == nullptr) {
                ctx.errors.error_undefined_array_access(this, array_tails[i]);
                return VarType::UNKNOWN;
            }
            final_type = *final_type.underlying_type;
        }
    }
    // get member
    if (member) {
        // assert current as datatype
        assert_type(ctx, final_type, VarType::DATA);
        // TODO: find datatype
        final_type = member->resolve(ctx);
    }

    return final_type;
}

bool gram::Identifier::assert_type(SemanticContext& ctx, VarType& var_type, VarType expected_type) {
    if (var_type.kind == expected_type.kind)
        return true;
    else if (var_type == VarType::Kind::UNKNOWN) {
        ctx.errors.error_undefined_id(this);
        return false;
    }
    ctx.errors.error_mismatch_id(this, var_type, expected_type);
    return false;
}

std::string gram::Identifier::tostring() {
    std::string out = var->tostring();
    for (auto tail : array_tails) {
        out += '[' + tail->tostring() + ']';
    }

    if (member) {
        out += '.' + member->tostring();
    }
    return out;
}