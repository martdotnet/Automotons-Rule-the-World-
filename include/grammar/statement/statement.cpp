#include "statement.hpp"
#include "all.hpp"
#include <sstream>

gram::Statement::Statement(Position pos) : pos(pos) {}

gram::Statement* gram::Statement::parse_variant(TokenContext& ctx, bool consume_nl) {
    Statement* stmt;
    switch (ctx.tokens.peek_real_token()->type) {
        case DEFINE:
            stmt = ctx.arena.alloc<StmtDefine>(ctx);
            break;
        case IF:
            stmt = ctx.arena.alloc<StmtIf>(ctx);
            break;
        case FOR:
            stmt = ctx.arena.alloc<StmtFor>(ctx);
            break;
        case WHILE:
            stmt = ctx.arena.alloc<StmtWhile>(ctx);
            break;
        case FOREACH:
            stmt = ctx.arena.alloc<StmtForeach>(ctx);
            break;
        case CALL:
            stmt = ctx.arena.alloc<StmtCall>(ctx);
            break;
        case BREAK:
            stmt = ctx.arena.alloc<StmtBreak>(ctx);
            break;
        case SKIP:
            stmt = ctx.arena.alloc<StmtSkip>(ctx);
            break;
        case RETURN:
            stmt = ctx.arena.alloc<StmtReturn>(ctx);
            break;
        case LET:
            stmt = ctx.arena.alloc<StmtLet>(ctx);
            break;
        case INC:
            stmt = ctx.arena.alloc<StmtInc>(ctx);
            break;
        case DEC:
            stmt = ctx.arena.alloc<StmtDec>(ctx);
            break;
        case IDENTIFIER:
            stmt = ctx.arena.alloc<StmtInit>(ctx);
            break;
        default:
            ctx.tokens.token_error(std::format("Expected statement, but received {}",
                                               ctx.tokens.peek_real_token()->print_type()));
    }
    // just make sure end of statement has a newline or EOF after
    if (ctx.tokens.peek().has_value()) {
        ctx.tokens.assert_token(TokenType::NEWLINE_CH, "a newline character", false);
        // we don't need to consume it since peek_real_token() already does that
    }

    return stmt;
}

std::vector<gram::Statement*> gram::Statement::parse_multiple(TokenContext& ctx) {
    std::vector<Statement*> stmts;
    while (ctx.tokens.peek_real_token().has_value()) {
        if (ctx.tokens.peek_real_token()->type == TokenType::END) {
            ctx.tokens.consume_real_token();
            break;
        }
        if (ctx.tokens.peek_real_token()->type == TokenType::ELSE) {
            break;
        }
        auto stmt = parse_variant(ctx);
        // if null, we just got a newline
        if (stmt) {
            stmts.push_back(stmt);
        }
    }
    return stmts;
}

std::string gram::Statement::tostring(std::vector<Statement*> stmts, bool indent) {
    std::ostringstream out;
    for (int i = 0; i < stmts.size(); i++) {
        if (indent) {
            out << "    ";
        }
        out << stmts[i]->tostring() << '\n';
    }
    out << "::\n";
    return out.str();
}