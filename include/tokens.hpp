#pragma once
#include <iostream>
#include <optional>
#include <string>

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
    EOF_CH,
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
    size_t line;
    size_t index;

    TokenData(TokenType ttype, std::optional<std::string> val, size_t line, size_t index)
        : type(ttype), value(val), line(line), index(index) {}

    const std::string print_type() {
        switch (type) {
            case TokenType::IF:
                return "IF";
            case TokenType::ELSE:
                return "ELSE";
            case TokenType::FOR:
                return "FOR";
            case TokenType::FOREACH:
                return "FOREACH";
            case TokenType::TO:
                return "TO";
            case TokenType::IN:
                return "IN";
            case TokenType::SEMI:
                return ";";
            case TokenType::WHILE:
                return "WHILE";
            case TokenType::DEFINE:
                return "DEFINE";
            case TokenType::CALL:
                return "CALL";
            case TokenType::COMMA:
                return ",";
            case TokenType::END:
                return "END";
            case TokenType::BREAK:
                return "BREAK";
            case TokenType::SKIP:
                return "SKIP";
            case TokenType::RETURN:
                return "RETURN";
            case TokenType::LET:
                return "LET";
            case TokenType::IDENTIFIER:
                return "IDENTIFIER";
            case TokenType::LITERAL_NUM:
                return "LITERAL NUM";
            case TokenType::LITERAL_STRING:
                return "LITERAL STRING";
            case TokenType::TRUE:
                return "TRUE";
            case TokenType::FALSE:
                return "FALSE";
            case TokenType::BRACK_L:
                return "[";
            case TokenType::BRACK_R:
                return "]";
            case TokenType::PERIOD:
                return ".";
            case TokenType::INC:
                return "INC";
            case TokenType::DEC:
                return "DEC";
            case TokenType::BY:
                return "BY";
            case TokenType::OR:
                return "OR";
            case TokenType::AND:
                return "AND";
            case TokenType::NOT:
                return "NOT";
            case TokenType::IF_EQ:
                return "==";
            case TokenType::IF_NEQ:
                return "!=";
            case TokenType::IF_GT:
                return ">";
            case TokenType::IF_LT:
                return "<";
            case TokenType::IF_GTEQ:
                return ">=";
            case TokenType::IF_LTEQ:
                return "<=";
            case TokenType::EQUALS:
                return "=";
            case TokenType::PLUS:
                return "+";
            case TokenType::MINUS:
                return "-";
            case TokenType::MULT:
                return "*";
            case TokenType::DIV:
                return "/";
            case TokenType::MOD:
                return "%";
            case TokenType::PAREN_L:
                return "(";
            case TokenType::PAREN_R:
                return ")";
            case TokenType::NEWLINE_CH:
                return "NEWLINE";
            case TokenType::EOF_CH:
                return "EOF";
            default:
                return "NONE";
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