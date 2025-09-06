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

gram::Statement* gram::Statement::parse_variant(Arena& arena, Pipe<TokenData>& tokens) {
    Statement* stmt;
    switch (tokens.peek()->type) {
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
        case NEWLINE_CH:
            tokens.consume();
            return Statement::parse_variant(arena, tokens);
        default:
            tokens.token_error(
                std::format("Expected statement, but received {}", tokens.peek()->print_type()));
    }

    if (!tokens.peek().has_value()) {
        return stmt;
    }

    tokens.assert_token(TokenType::NEWLINE_CH, "a newline character");
    tokens.consume();
    
    return stmt;
}

std::vector<gram::Statement*> gram::Statement::parse_multiple(Arena& arena,
                                                              Pipe<TokenData>& tokens) {
    std::vector<Statement*> stmts;
    while (tokens.peek().has_value()) {
        if (tokens.peek()->type == TokenType::END) {
            tokens.consume();
            break;
        }
        if (tokens.peek()->type == TokenType::ELSE) {
            break;
        }
        stmts.push_back(parse_variant(arena, tokens));
    }
    return stmts;
}

std::string gram::Statement::assemble() {
    throw std::runtime_error("Cannot assemble code from base class Statement.");
}