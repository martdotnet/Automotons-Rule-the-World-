#include "statement.hpp"
#include "all.hpp"
#include <sstream>

gram::Statement::Statement(Position pos) : pos(pos) {}

gram::Statement* gram::Statement::parse_variant(Arena& arena, Pipe<TokenData>& tokens,
                                                bool consume_nl) {
    Statement* stmt;
    switch (tokens.peek_real_token()->type) {
        case DEFINE:
            stmt = arena.alloc<StmtDefine>(arena, tokens);
            break;
        case IF:
            stmt = arena.alloc<StmtIf>(arena, tokens);
            break;
        case FOR:
            stmt = arena.alloc<StmtFor>(arena, tokens);
            break;
        case WHILE:
            stmt = arena.alloc<StmtWhile>(arena, tokens);
            break;
        case FOREACH:
            stmt = arena.alloc<StmtForeach>(arena, tokens);
            break;
        case CALL:
            stmt = arena.alloc<StmtCall>(arena, tokens);
            break;
        case BREAK:
            stmt = arena.alloc<StmtBreak>(tokens);
            break;
        case SKIP:
            stmt = arena.alloc<StmtSkip>(tokens);
            break;
        case RETURN:
            stmt = arena.alloc<StmtReturn>(arena, tokens);
            break;
        case LET:
            stmt = arena.alloc<StmtLet>(arena, tokens);
            break;
        case INC:
            stmt = arena.alloc<StmtInc>(arena, tokens);
            break;
        case DEC:
            stmt = arena.alloc<StmtDec>(arena, tokens);
            break;
        case IDENTIFIER:
            stmt = arena.alloc<StmtInit>(arena, tokens);
            break;
        default:
            tokens.token_error(std::format("Expected statement, but received {}",
                                           tokens.peek_real_token()->print_type()));
    }
    auto next_t = tokens.peek_real_token();
    auto next_n = tokens.peek();

    // just make sure end of statement has a newline or EOF after
    if (tokens.peek().has_value()) {
        tokens.assert_token(TokenType::NEWLINE_CH, "a newline character", false);
        // we don't need to consume it since peek_real_token() already does that
    }

    return stmt;
}

std::vector<gram::Statement*> gram::Statement::parse_multiple(Arena& arena,
                                                              Pipe<TokenData>& tokens) {
    std::vector<Statement*> stmts;
    while (tokens.peek_real_token().has_value()) {
        if (tokens.peek_real_token()->type == TokenType::END) {
            tokens.consume_real_token();
            break;
        }
        if (tokens.peek_real_token()->type == TokenType::ELSE) {
            break;
        }
        auto stmt = parse_variant(arena, tokens);
        // if null, we just got a newline
        if (stmt) {
            stmts.push_back(stmt);
        }
    }
    return stmts;
}

std::string gram::Statement::tostring(Statement* stmt) {
    if (StmtLet* stmt_let = dynamic_cast<StmtLet*>(stmt)) {
        return StmtLet::tostring(stmt_let);
    }
    else if (StmtInit* stmt_init = dynamic_cast<StmtInit*>(stmt)) {
        return StmtInit::tostring(stmt_init);
    }
    else if (StmtInc* stmt_inc = dynamic_cast<StmtInc*>(stmt)) {
        return StmtInc::tostring(stmt_inc);
    }
    else if (StmtDec* stmt_dec = dynamic_cast<StmtDec*>(stmt)) {
        return StmtDec::tostring(stmt_dec);
    }
    else if (StmtIf* stmt_if = dynamic_cast<StmtIf*>(stmt)) {
        return StmtIf::tostring(stmt_if);
    }
    else if (StmtFor* stmt_for = dynamic_cast<StmtFor*>(stmt)) {
        return StmtFor::tostring(stmt_for);
    }
    else if (StmtForeach* stmt_foreach = dynamic_cast<StmtForeach*>(stmt)) {
        return StmtForeach::tostring(stmt_foreach);
    }
    else if (StmtWhile* stmt_while = dynamic_cast<StmtWhile*>(stmt)) {
        return StmtWhile::tostring(stmt_while);
    }
    else if (StmtDefine* stmt_define = dynamic_cast<StmtDefine*>(stmt)) {
        return StmtDefine::tostring(stmt_define);
    }
    else if (StmtCall* stmt_call = dynamic_cast<StmtCall*>(stmt)) {
        return StmtCall::tostring(stmt_call);
    }
    else if (StmtReturn* stmt_return = dynamic_cast<StmtReturn*>(stmt)) {
        return StmtReturn::tostring(stmt_return);
    }
    else if (StmtBreak* stmt_break = dynamic_cast<StmtBreak*>(stmt)) {
        return "break";
    }
    else if (StmtSkip* stmt_skip = dynamic_cast<StmtSkip*>(stmt)) {
        return "skip";
    }
    throw std::invalid_argument("Unimplemented statement argument");
}

std::string gram::Statement::tostring(std::vector<Statement*> stmts, bool indent) {
    std::ostringstream out;
    for (int i = 0; i < stmts.size(); i++) {
        if (indent) {
            out << "    ";
        }
        out << Statement::tostring(stmts[i]) << '\n';
    }
    out << "::\n";
    return out.str();
}