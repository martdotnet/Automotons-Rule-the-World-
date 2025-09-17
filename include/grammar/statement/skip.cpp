#include "skip.hpp"
#include "semantics/sem_errors.hpp"
#include "semantics/table.hpp"

using namespace sem;

gram::StmtSkip::StmtSkip(TokenContext& ctx) : Statement(ctx.tokens.consume_real_token().pos) {}

void gram::StmtSkip::parse(TokenContext& ctx) {
    // does nothing
}

void gram::StmtSkip::semanticize(SemanticContext& ctx) {
    auto& scope = ctx.table.current();
    // try to find a valid skip in all scope refs
    BlockScope* cur = scope;
    while (cur) {
        switch (cur->type) {
            case ScopeType::FOR:
            case ScopeType::FOREACH:
            case ScopeType::WHILE:
                cur->record_skip(this);
                return;
            default:
                cur = cur->parent;
                break;
        }
    }
    ctx.errors.error_invalid_skip(scope, this);
}

std::string gram::StmtSkip::tostring() {
    return "skip";
}