#include "syntax/parse.hpp"

#include "grammar/expression/excall.hpp"
#include "grammar/expression/expression.hpp"
#include "grammar/expression/literal.hpp"
#include "grammar/expression/not.hpp"
#include "grammar/expression/operation.hpp"
#include "grammar/expression/prior.hpp"
#include "grammar/expression/unary.hpp"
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
#include "parse.hpp"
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
        out << "{" << print_tree(oper->left) << " " << print_tree(oper->operation) << " "
            << print_tree(oper->right) << "}";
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
        if (lit->type == VarType::STRING) {
            out << "'" << lit->value << "'";
        }
        else {
            out << lit->value;
        }
    }
    else if (ExpressionCall* call = dynamic_cast<ExpressionCall*>(expr)) {
        out << print_tree(call->id) << "(";
        if (call->args.size() > 0) {
            for (int i = 0; i < call->args.size() - 1; i++) {
                out << print_tree(call->args[i]) << ", ";
            }
            out << print_tree(call->args[call->args.size() - 1]) << ")";
        }
        else {
            out << ")";
        }
    }
    else if (ExpressionUnary* un = dynamic_cast<ExpressionUnary*>(expr)) {
        out << "(" << print_tree(un->op) << print_tree(un->expr) << ")";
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
        BlockLineVisitor visitor;
        // if expr,
        out << "if " << ParseTree::print_tree(stmt_if->expr) << std::visit(visitor, stmt_if->stmts);
        if (stmt_if->elifs.size() > 0) {
            for (int i = 0; i < stmt_if->elifs.size(); i++) {
                // else if expr,
                out << "else if "
                    << ParseTree::print_tree(stmt_if->elifs[i]->expr)
                    // stmts*
                    << std::visit(visitor, stmt_if->elifs[i]->stmts);
            }
        }
        if (stmt_if->p_else) {
            out << "else" << std::visit(visitor, stmt_if->p_else->stmts);
        }
    }
    else if (StmtFor* stmt_for = dynamic_cast<StmtFor*>(stmt)) {
        struct {
            std::string operator()(ForHeaderC* c_header) {
                StatementVisitor stmt_visitor;
                std::stringstream header;
                header << std::visit(stmt_visitor, c_header->init) << "; "
                       << ParseTree::print_tree(c_header->expr) << "; "
                       << std::visit(stmt_visitor, c_header->end);
                return header.str();
            }
            std::string operator()(ForHeaderSimple* simple_header) {
                StatementVisitor stmt_visitor;
                std::stringstream header;
                header << std::visit(stmt_visitor, simple_header->init) << " to "
                       << ParseTree::print_tree(simple_header->expr);
                return header.str();
            }
        } for_visitor;
        BlockLineVisitor visitor;

        out << "for " << std::visit(for_visitor, stmt_for->header)
            << std::visit(visitor, stmt_for->stmts);
    }
    else if (StmtForeach* stmt_foreach = dynamic_cast<StmtForeach*>(stmt)) {
        BlockLineVisitor visitor;
        out << "foreach let " << ParseTree::print_tree(stmt_foreach->var) << " in "
            << ParseTree::print_tree(stmt_foreach->id) << std::visit(visitor, stmt_foreach->stmts);
    }
    else if (StmtWhile* stmt_while = dynamic_cast<StmtWhile*>(stmt)) {
        BlockLineVisitor visitor;
        out << "while " << ParseTree::print_tree(stmt_while->expr)
            << std::visit(visitor, stmt_while->stmts);
    }
    else if (StmtDefine* stmt_define = dynamic_cast<StmtDefine*>(stmt)) {
        BlockLineVisitor visitor;
        out << "define " << ParseTree::print_tree(stmt_define->var) << "(";
        for (int i = 0; i < stmt_define->params.size(); i++) {
            out << ParseTree::print_tree(stmt_define->params[i]);
            if (i != stmt_define->params.size() - 1) {
                out << ", ";
            }
        }
        out << ")" << std::visit(visitor, stmt_define->stmts);
    }
    else if (StmtCall* stmt_call = dynamic_cast<StmtCall*>(stmt)) {
        out << "call " << ParseTree::print_tree(stmt_call->call);
    }
    else if (StmtReturn* stmt_return = dynamic_cast<StmtReturn*>(stmt)) {
        out << "return";
        if (stmt_return->expr) {
            out << " " << ParseTree::print_tree(stmt_return->expr);
        }
    }
    else if (StmtBreak* stmt_break = dynamic_cast<StmtBreak*>(stmt)) {
        out << "break";
    }
    else if (StmtSkip* stmt_skip = dynamic_cast<StmtSkip*>(stmt)) {
        out << "skip";
    }
    auto a = out.str();
    return a;
}

std::string ParseTree::print_tree(std::vector<Statement*> stmts, bool indented) {
    std::stringstream out;
    for (int i = 0; i < stmts.size(); i++) {
        if (indented) {
            out << "    ";
        }
        out << print_tree(stmts[i]) << '\n';
    }
    out << "::\n";
    return out.str();
}

std::string ParseTree::print_tree(Program* prog) {
    std::stringstream out;
    for (int i = 0; i < prog->stmts.size(); i++) {
        out << print_tree(prog->stmts[i]) << '\n';
    }
    return out.str();
}

std::string ParseTree::print_tree(OperatorType op) {
    switch (op) {
        case gram::OperatorType::OR:
            return "||";
        case gram::OperatorType::AND:
            return "&&";
        case gram::OperatorType::IF_EQ:
            return "==";
        case gram::OperatorType::IF_NEQ:
            return "!=";
        case gram::OperatorType::IF_GT:
            return ">";
        case gram::OperatorType::IF_LT:
            return "<";
        case gram::OperatorType::IF_GTEQ:
            return ">=";
        case gram::OperatorType::IF_LTEQ:
            return "<=";
        case gram::OperatorType::ADD:
            return "+";
        case gram::OperatorType::SUB:
            return "-";
        case gram::OperatorType::MULT:
            return "*";
        case gram::OperatorType::DIV:
            return "/";
        case gram::OperatorType::MOD:
            return "%";
        default:
            return "";
    }
}