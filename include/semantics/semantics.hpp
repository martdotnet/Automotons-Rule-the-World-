#pragma once
#include "grammar/program.hpp"
#include "grammar/statement/all.hpp"
#include "sem_errors.hpp"
#include "table.hpp"

namespace sem {
    using namespace gram;
    class Semantics {
      private:
        Arena arena_;
        SemanticErrors tracker_;
        ScopeTable scope_table_;

      public:
        Semantics(std::string& file, Program* prog)
            : arena_(), tracker_(file), scope_table_(arena_) {
            auto ctx = SemanticContext(arena_, scope_table_, tracker_);
            for (auto& stmt : prog->stmts) {
                stmt->semanticize(ctx);
            }
        }
    };
} // namespace sem