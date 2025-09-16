#pragma once
#include "position.hpp"
#include <iostream>
#include <optional>
#include <string>

namespace token {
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
        // Special
        NEWLINE_CH,
        SPACE,
        TAB,
        QUOTE,
        APOST,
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
                case TokenType::IF:
                    return "'if'";
                case TokenType::ELSE:
                    return "'else'";
                case TokenType::FOR:
                    return "'for'";
                case TokenType::FOREACH:
                    return "'foreach'";
                case TokenType::TO:
                    return "'to'";
                case TokenType::IN:
                    return "'in'";
                case TokenType::SEMI:
                    return "';'";
                case TokenType::WHILE:
                    return "'while'";
                case TokenType::DEFINE:
                    return "'define'";
                case TokenType::CALL:
                    return "'call'";
                case TokenType::COMMA:
                    return "','";
                case TokenType::END:
                    return "'end'";
                case TokenType::BREAK:
                    return "'break'";
                case TokenType::SKIP:
                    return "'skip'";
                case TokenType::RETURN:
                    return "'return'";
                case TokenType::LET:
                    return "'let'";
                case TokenType::IDENTIFIER:
                    return "'identifier'";
                case TokenType::LITERAL_NUM:
                    return "'literal(number)'";
                case TokenType::LITERAL_STRING:
                    return "'literal(string)'";
                case TokenType::TRUE:
                    return "'true'";
                case TokenType::FALSE:
                    return "'false'";
                case TokenType::BRACK_L:
                    return "'['";
                case TokenType::BRACK_R:
                    return "']'";
                case TokenType::PERIOD:
                    return "'.'";
                case TokenType::INC:
                    return "'inc'";
                case TokenType::DEC:
                    return "'dec'";
                case TokenType::BY:
                    return "'by'";
                case TokenType::OR:
                    return "'or'";
                case TokenType::AND:
                    return "'and'";
                case TokenType::NOT:
                    return "'not'";
                case TokenType::IF_EQ:
                    return "'=='";
                case TokenType::IF_NEQ:
                    return "'!='";
                case TokenType::IF_GT:
                    return "'>'";
                case TokenType::IF_LT:
                    return "'<'";
                case TokenType::IF_GTEQ:
                    return "'>='";
                case TokenType::IF_LTEQ:
                    return "'<='";
                case TokenType::EQUALS:
                    return "'='";
                case TokenType::PLUS:
                    return "'+'";
                case TokenType::MINUS:
                    return "'-'";
                case TokenType::MULT:
                    return "'*'";
                case TokenType::DIV:
                    return "'/'";
                case TokenType::MOD:
                    return "'%'";
                case TokenType::PAREN_L:
                    return "'('";
                case TokenType::PAREN_R:
                    return "')'";
                case TokenType::NEWLINE_CH:
                    return "'(newline)'";
                default:
                    return "(none)";
            }
        }

        void print_token() {
            std::cout << print_type();

            if (value.has_value()) {
                std::cout << " with " << value.value() << std::endl;
            }
            else {
                std::cout << std::endl;
            }
        }
    };
} // namespace token