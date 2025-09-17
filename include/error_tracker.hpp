#pragma once
#include "position.hpp"
#include <format>
#include <iostream>
#include <queue>
#include <string>

class ErrorTrackerBase {
  public:
    struct ErrorInfo {
        std::string error_type;
        std::string message;
        Position pos;

        ErrorInfo(Position pos, std::string type, std::string message)
            : error_type(type), message(message), pos(pos) {}
    };

  protected:
    std::queue<ErrorInfo> errors;
    std::queue<ErrorInfo> warnings;
    std::string file;

  public:
    void push_warning(ErrorInfo&& warning) {
        warnings.push(warning);
    }

    void push_error(ErrorInfo&& error) {
        errors.push(error);
    }

    void print_all() {
        while (warnings.size() > 0) {
            auto warning = warnings.front();
            std::cerr << std::format(
                "WARNING::({}) -\n    File: \"{}\" -> Line: ({}),\n    Error '{}' : {}\n",
                warning.pos, file, warning.pos, warning.error_type, warning.message);
            warnings.pop();
        }
        while (errors.size() > 0) {
            auto error = errors.front();
            std::cerr << std::format(
                "ERROR::({}) -\n    File: \"{}\" -> Line: ({}),\n    Error '{}' : {}\n", error.pos,
                file, error.pos, error.error_type, error.message);
            errors.pop();
        }
    }

    ErrorTrackerBase() = delete;
    ErrorTrackerBase(std::string& file) : file(file) {}

    ~ErrorTrackerBase() {
        print_all();
    }
};