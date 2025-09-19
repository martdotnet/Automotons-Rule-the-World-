#include "statement.hpp"
#include "all.hpp"
#include <sstream>

gram::Statement::Statement(Position pos) : pos(pos) {}

gram::Statement* gram::Statement::parse_bare_variant(TokenContext& ctx) {
    Statement* stmt;
    switch (ctx.tokens.peek()->type) {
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
                                               ctx.tokens.peek()->print_type()));
    }
    return stmt;
}

gram::Statement* gram::Statement::parse_variant(TokenContext& ctx) {
    Statement* stmt = parse_bare_variant(ctx);

    // just make sure end of statement has a newline or EOF after
    if (ctx.tokens.peek().has_value()) {
        ctx.tokens.assert_token(TokenType::NEWLINE_CH, "a newline character");
        ctx.tokens.consume();
    }

    return stmt;
}

std::vector<gram::Statement*> gram::Statement::parse_multiple(TokenContext& ctx) {
    std::vector<Statement*> stmts;
    while (ctx.tokens.peek().has_value()) {
        if (ctx.tokens.peek()->type == TokenType::END) {
            ctx.tokens.consume();
            break;
        }
        if (ctx.tokens.peek()->type == TokenType::ELSE) {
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