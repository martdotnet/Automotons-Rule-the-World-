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
        std::string file;
        Position pos;

        ErrorInfo(std::string file, Position pos, std::string type, std::string message)
            : error_type(type), message(message), file(file), pos(pos) {}
    };

  protected:
    std::queue<ErrorInfo> errors;
    std::queue<ErrorInfo> warnings;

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
                warning.pos, warning.file, warning.pos, warning.error_type, warning.message);
            warnings.pop();
        }
        while (errors.size() > 0) {
            auto error = errors.front();
            std::cerr << std::format(
                "ERROR::({}) -\n    File: \"{}\" -> Line: ({}),\n    Error '{}' : {}\n", error.pos,
                error.file, error.pos, error.error_type, error.message);
            errors.pop();
        }
    }

    ~ErrorTrackerBase() {
        print_all();
    }
};