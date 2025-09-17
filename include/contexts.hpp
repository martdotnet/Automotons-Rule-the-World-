#pragma once
// incompletes
namespace token {
    struct TokenData;
}

class Arena;
class SyntaxErrors;
template <typename T> class Pipe;
template <> class Pipe<token::TokenData>;

namespace sem {
    class ScopeTable;
    class SemanticErrors;
} // namespace sem

struct TokenContext {
    Arena& arena;
    SyntaxErrors& errors;
    Pipe<token::TokenData>& tokens;

    TokenContext(Arena& arena, SyntaxErrors& errors, Pipe<token::TokenData>& tokens)
        : errors(errors), tokens(tokens), arena(arena) {}
};

struct SemanticContext {
    Arena& arena;
    sem::ScopeTable& table;
    sem::SemanticErrors& errors;

    SemanticContext(Arena& arena, sem::ScopeTable& table, sem::SemanticErrors& errors)
        : errors(errors), table(table), arena(arena) {}
};