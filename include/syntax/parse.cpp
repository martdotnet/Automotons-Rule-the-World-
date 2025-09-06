#include "syntax/parse.hpp"

#include "grammar/expression/excall.hpp"
#include "grammar/expression/expression.hpp"
#include "grammar/expression/literal.hpp"
#include "grammar/expression/not.hpp"
#include "grammar/expression/operation.hpp"
#include "grammar/expression/prior.hpp"
#include "grammar/statement/break.hpp"
#include "grammar/statement/call.hpp"
#include "grammar/statement/dec.hpp"
#include "grammar/statement/define.hpp"
#include "grammar/statement/for.hpp"
#include "grammar/statement/foreach.hpp"
#include "grammar/statement/if.hpp"
#include "grammar/statement/inc.hpp"
#include "grammar/statement/init.hpp"
#include "grammar/statement/let.hpp"
#include "grammar/statement/return.hpp"
#include "grammar/statement/skip.hpp"
#include "grammar/statement/while.hpp"
#include <sstream>
#include <string>
#include <variant>

/// Statement casts

std::string ParseTree::print_tree(VarDeclare* id) {
    return id->name;
}

std::string ParseTree::print_tree(Expression* expr) {
    std::stringstream out;
    if (ExpressionOperation* oper = dynamic_cast<ExpressionOperation*>(expr)) {
        out << print_tree(oper->left);
        switch (oper->operation) {
            case gram::OperatorType::OR:
                out << " || ";
                break;
            case gram::OperatorType::AND:
                out << " && ";
                break;
            case gram::OperatorType::IF_EQ:
                out << " == ";
                break;
            case gram::OperatorType::IF_NEQ:
                out << " != ";
                break;
            case gram::OperatorType::IF_GT:
                out << " > ";
                break;
            case gram::OperatorType::IF_LT:
                out << " < ";
                break;
            case gram::OperatorType::IF_GTEQ:
                out << " >= ";
                break;
            case gram::OperatorType::IF_LTEQ:
                out << " <= ";
                break;
            case gram::OperatorType::ADD:
                out << " + ";
                break;
            case gram::OperatorType::SUB:
                out << " - ";
                break;
            case gram::OperatorType::MULT:
                out << " * ";
                break;
            case gram::OperatorType::DIV:
                out << " / ";
                break;
            case gram::OperatorType::MOD:
                out << " % ";
                break;
            default:
                break;
        }
        out << print_tree(oper->right);
    }
    else if (ExpressionNot* not_op = dynamic_cast<ExpressionNot*>(expr)) {
        out << "!" << print_tree(not_op->expr);
    }
    else if (ExpressionPrior* prior = dynamic_cast<ExpressionPrior*>(expr)) {
        out << "(" << print_tree(prior->expr) << ")";
    }
    else if (Identifier* ident = dynamic_cast<Identifier*>(expr)) {
        out << print_tree(ident->decl);
        for (auto tail : ident->array_tails) {
            out << "[" << print_tree(tail) << "]";
        }
        if (ident->member) {
            out << "." << print_tree(ident->member);
        }
    }
    else if (Literal* lit = dynamic_cast<Literal*>(expr)) {
        switch (lit->type) {
            case gram::VarType::BOOL:
                out << "(bool)";
                break;
            case gram::VarType::NUM:
                out << "(num)";
                break;
            case gram::VarType::STRING:
                out << "(string)";
                break;
            case gram::VarType::ARRAY:
                out << "(array)";
                break;
            case gram::VarType::DATA:
                out << "(datatype)";
                break;
        }
        out << lit->value;
    }
    else if (ExpressionPrior* prior = dynamic_cast<ExpressionPrior*>(expr)) {
        out << "(" << print_tree(prior->expr) << ")";
    }
    else if (ExpressionCall* call = dynamic_cast<ExpressionCall*>(expr)) {
        out << "call" << print_tree(call->id) << "(";
        for (int i = 0; i < call->args.size() - 1; i++) {
            out << print_tree(call->args[i]) << ", ";
        }
        out << print_tree(call->args[call->args.size() - 1]) << ")";
    }
    return out.str();
}

std::string ParseTree::print_tree(Statement* stmt) {
    std::stringstream out;
    if (StmtLet* stmt_let = dynamic_cast<StmtLet*>(stmt)) {
        out << "let " << ParseTree::print_tree(stmt_let->var);

        if (stmt_let->expr) {
            out << " = " << ParseTree::print_tree(stmt_let->expr);
        }
    }
    else if (StmtInit* stmt_init = dynamic_cast<StmtInit*>(stmt)) {

        out << ParseTree::print_tree(stmt_init->id) << " = "
            << ParseTree::print_tree(stmt_init->expr);
    }
    else if (StmtInc* stmt_inc = dynamic_cast<StmtInc*>(stmt)) {
        out << "inc " << ParseTree::print_tree(stmt_inc->id);
        if (stmt_inc->expr) {
            out << " by " << ParseTree::print_tree(stmt_inc->expr);
        }
    }
    else if (StmtDec* stmt_dec = dynamic_cast<StmtDec*>(stmt)) {
        out << "dec " << ParseTree::print_tree(stmt_dec->id);
        if (stmt_dec->expr) {
            out << " by " << ParseTree::print_tree(stmt_dec->expr);
        }
    }
    else if (StmtIf* stmt_if = dynamic_cast<StmtIf*>(stmt)) {
        // if expr,
        out << "if " << ParseTree::print_tree(stmt_if->expr) << ",\n";
        // stmts*
        out << ParseTree::print_tree(stmt_if->stmts, true);
        if (stmt_if->elifs.size() > 0) {
            for (int i = 0; i < stmt_if->elifs.size(); i++) {
                // else if expr,
                out << "else if " << ParseTree::print_tree(stmt_if->elifs[i]->expr)
                    << ",\n"
                    // stmts*
                    << ParseTree::print_tree(stmt_if->elifs[i]->stmts, true);
            }
        }
        if (stmt_if->p_else) {
            // else,
            // stmts*
            out << "else,\n" << ParseTree::print_tree(stmt_if->p_else->stmts, true);
        }
        out << "end";
    }
    else if (StmtFor* stmt_for = dynamic_cast<StmtFor*>(stmt)) {
        struct {
            std::stringstream header;
            void operator()(ForHeaderC* c_header) {
                // header init
                ParseTree::StmtVisitor visitor_init;
                std::visit(visitor_init, c_header->init);
                // expr
                header << visitor_init.stmt_str.str() << "; " << ParseTree::print_tree(c_header->expr)
                << "; ";
                // end
                ParseTree::StmtVisitor visitor_end;
                std::visit(visitor_end, c_header->end);
                header << visitor_end.stmt_str.str() << ",\n";
            }
            void operator()(ForHeaderSimple* simple_header) {
                // init or let
                ParseTree::StmtVisitor visitor;
                std::visit(visitor, simple_header->init);
                header << visitor.stmt_str.str() << " to "
                       << ParseTree::print_tree(simple_header->expr) << ",\n";
            }
        } vistor;
        std::visit(vistor, stmt_for->header);
        out << "for " << vistor.header.str() << ParseTree::print_tree(stmt_for->stmts, true)
            << "end";
    }
    else if (StmtForeach* stmt_foreach = dynamic_cast<StmtForeach*>(stmt)) {
        out << "foreach let " << ParseTree::print_tree(stmt_foreach->var) << " in "
            << ParseTree::print_tree(stmt_foreach->id) << ",\n"
            << ParseTree::print_tree(stmt_foreach->stmts, true) << "end";
    }
    else if (StmtWhile* stmt_while = dynamic_cast<StmtWhile*>(stmt)) {
        out << "while " << ParseTree::print_tree(stmt_while->expr) << ",\n"
            << ParseTree::print_tree(stmt_while->stmts, true) << "end";
    }
    else if (StmtDefine* stmt_define = dynamic_cast<StmtDefine*>(stmt)) {
        out << "define " << ParseTree::print_tree(stmt_define->var) << "(";
        for (int i = 0; i < stmt_define->params.size(); i++) {
            out << ParseTree::print_tree(stmt_define->params[i]);
            if (i != stmt_define->params.size() - 1) {
                out << ", ";
            }
        }
        out << ")" << ",\n" << ParseTree::print_tree(stmt_define->stmts, true) << "end";
    }
    else if (StmtCall* stmt_call = dynamic_cast<StmtCall*>(stmt)) {
        out << "call " << ParseTree::print_tree(stmt_call->id) << "(";
        for (int i = 0; i < stmt_call->args.size(); i++) {
            out << ParseTree::print_tree(stmt_call->args[i]);
            if (i != stmt_call->args.size() - 1) {
                out << ", ";
            }
        }
        out << ")";
    }
    else if (StmtReturn* stmt_return = dynamic_cast<StmtReturn*>(stmt)) {
        out << "return ";
        if (stmt_return->expr) {
            out << ParseTree::print_tree(stmt_return->expr);
        }
    }
    else if (StmtBreak* stmt_break = dynamic_cast<StmtBreak*>(stmt)) {
        out << "break";
    }
    else if (StmtSkip* stmt_skip = dynamic_cast<StmtSkip*>(stmt)) {
        out << "skip";
    }

    return out.str();
}

std::string ParseTree::print_tree(std::vector<Statement*> stmts, bool indented) {
    std::stringstream out;
    for (int i = 0; i < stmts.size(); i++) {
        if (indented) {
            out << "    ";
        }
        out << print_tree(stmts[i]) << "\n";
    }
    return out.str();
}

std::string ParseTree::print_tree(Program* prog) {
    return print_tree(prog->stmts);
}
