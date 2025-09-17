#include "break.hpp"
#include "semantics/sem_errors.hpp"
#include "semantics/table.hpp"

using namespace sem;

gram::StmtBreak::StmtBreak(TokenContext& ctx) : Statement(ctx.tokens.consume_real_token().pos) {}

// doesn't do anything
void gram::StmtBreak::parse(TokenContext& ctx) {}

void gram::StmtBreak::semanticize(SemanticContext& ctx) {
    auto& scope = ctx.table.current();
    // try to find a valid break in all scope refs
    BlockScope* cur = scope;
    while (cur) {
        switch (cur->type) {
            case ScopeType::FOR:
            case ScopeType::FOREACH:
            case ScopeType::WHILE:
                cur->record_break(this);
                return;
            default:
                cur = cur->parent;
                break;
        }
    }
    ctx.errors.error_invalid_break(scope, this);
}

std::string gram::StmtBreak::tostring() {
    return "break";
}