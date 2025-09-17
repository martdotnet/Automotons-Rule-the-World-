#pragma once
#include "error_tracker.hpp"

class SyntaxErrors : ErrorTrackerBase {
  public:
    SyntaxErrors(std::string& file) : ErrorTrackerBase(file) {}
};