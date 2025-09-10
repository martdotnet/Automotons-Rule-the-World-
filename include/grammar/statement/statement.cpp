#include "statement.hpp"

#include "break.hpp"
#include "call.hpp"
#include "dec.hpp"
#include "define.hpp"
#include "for.hpp"
#include "foreach.hpp"
#include "if.hpp"
#include "inc.hpp"
#include "init.hpp"
#include "let.hpp"
#include "return.hpp"
#include "skip.hpp"
#include "while.hpp"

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
            stmt = arena.alloc<StmtBreak>();
            break;
        case SKIP:
            stmt = arena.alloc<StmtSkip>();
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

std::string gram::Statement::assemble() {
    throw std::runtime_error("Cannot assemble code from base class Statement.");
}