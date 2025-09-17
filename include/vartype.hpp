#pragma once
#include <format>
#include <string>

struct VarType {
    enum Kind { UNKNOWN, BOOL, NUM, STRING, NONE, FUNCTION, TEMPLATE, ARRAY, DATA };
    Kind kind;
    // valid for ARRAY only
    VarType* underlying_type;
    // valid for Data only
    // DataType* data_ref;

    VarType(Kind kind, VarType* under = nullptr) : kind(kind), underlying_type(under) {}

    bool operator==(const VarType& other) const {
        auto* this_type = this;
        auto* other_type = &other;

        while (this_type != nullptr && other_type != nullptr) {
            if (this_type->kind != other_type->kind) {
                return false;
            }
            // goto underlying type
            this_type = this_type->underlying_type;
            other_type = other_type->underlying_type;
        }
        // one or both are nullptr
        return (this_type == other_type);
    }

    static std::string tostring(VarType type) {
        switch (type.kind) {
            case VarType::UNKNOWN:
                return "unknown";
            case VarType::BOOL:
                return "boolean";
            case VarType::NUM:
                return "number";
            case VarType::STRING:
                return "string";
            case NONE:
                return "<none>";
            case VarType::FUNCTION:
                return "<function>";
            case VarType::TEMPLATE:
                return "<template>";
            case VarType::ARRAY:
                return "<array> " + VarType::tostring(*type.underlying_type);
            case VarType::DATA:
                return "<datatype>";
        }
        throw std::invalid_argument(
            std::format("Given VarType value {} is out of bounds", (int)type.kind));
    }
};