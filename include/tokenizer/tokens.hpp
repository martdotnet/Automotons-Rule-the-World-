#pragma once
#include "position.hpp"
#include <optional>
#include <string>

namespace token {
    // Token types that can appear in a .mtn file.
    // Some token types are never in a TokenData object.
    enum TokenType {
        UNKNOWN,
        // Control Logic
        IF,
        ELSE,
        //
        FOR,
        FOREACH,
        TO,
        IN,
        SEMI,
        //
        WHILE,
        //
        DEFINE,
        CALL,
        //
        COLON,
        COMMA,
        END,
        BREAK,
        SKIP,
        RETURN,
        // Values
        LET,
        IDENTIFIER,
        BRACK_L,
        BRACK_R,
        PERIOD,
        // Literals
        LITERAL_NUM,
        LITERAL_STRING,
        TRUE,
        FALSE,
        // Quick Add/Sub
        INC,
        DEC,
        BY,
        // DO NOT CHANGE ORDER OF THESE VARS BELOW :
        // Boolean Logic
        OR,
        AND,
        NOT,
        IF_EQ,
        IF_NEQ,
        IF_GT,
        IF_LT,
        IF_GTEQ,
        IF_LTEQ,
        // Math
        PLUS,
        MINUS,
        MULT,
        DIV,
        MOD,
        //
        PAREN_L,
        PAREN_R,
        // IF UPPER IS CHANGED, REFLECT TO OperatorType
        EQUALS,
        // Whitespace
        NEWLINE_CH,
        SPACE,
        TAB,
        // Strings
        QUOTE,
        APOST,
        GRAVE,
        // comments
        COMMENT,
        MULTILINE_COMMENT,
    };

    struct TokenData {
        TokenType type;
        std::optional<std::string> value;
        Position pos;

        TokenData(TokenType ttype, std::optional<std::string> val, Position pos)
            : type(ttype), value(val), pos(pos) {}

        const std::string print_type() {
            switch (type) {
                case IF:
                    return "if";
                case ELSE:
                    return "else";
                case FOR:
                    return "for";
                case FOREACH:
                    return "foreach";
                case TO:
                    return "to";
                case IN:
                    return "in";
                case SEMI:
                    return ";";
                case WHILE:
                    return "while";
                case DEFINE:
                    return "define";
                case CALL:
                    return "call";
                case COMMA:
                    return ",";
                case END:
                    return "end";
                case BREAK:
                    return "break";
                case SKIP:
                    return "skip";
                case RETURN:
                    return "return";
                case LET:
                    return "let";
                case IDENTIFIER:
                    return *value;
                case LITERAL_NUM:
                    return std::format("<number>({})", *value);
                case LITERAL_STRING:
                    return std::format("<string>('{}')", *value);
                case TRUE:
                    return "<boolean>(true)";
                case FALSE:
                    return "<boolean>(false)";
                case BRACK_L:
                    return "[";
                case BRACK_R:
                    return "]";
                case PERIOD:
                    return ".";
                case INC:
                    return "inc";
                case DEC:
                    return "dec";
                case BY:
                    return "by";
                case OR:
                    return "or";
                case AND:
                    return "and";
                case NOT:
                    return "not";
                case IF_EQ:
                    return "==";
                case IF_NEQ:
                    return "!=";
                case IF_GT:
                    return ">";
                case IF_LT:
                    return "<";
                case IF_GTEQ:
                    return ">=";
                case IF_LTEQ:
                    return "<=";
                case EQUALS:
                    return "=";
                case PLUS:
                    return "+";
                case MINUS:
                    return "-";
                case MULT:
                    return "*";
                case DIV:
                    return "/";
                case MOD:
                    return "%";
                case PAREN_L:
                    return "(";
                case PAREN_R:
                    return ")";
                case NEWLINE_CH:
                    return "(newline)";
                case UNKNOWN:
                    return "<unknown>";
                case COLON:
                    return ":";
                case SPACE:
                    return " ";
                case TAB:
                    return "(tab)";
                case QUOTE:
                    return "\"";
                case APOST:
                    return "\'";
                case COMMENT:
                    return "<comment>";
                case MULTILINE_COMMENT:
                    return "<multiline comment>";
                case GRAVE:
                    return "`";
            }
            return "<none>";
        }
    };
} // namespace token