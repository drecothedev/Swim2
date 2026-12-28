#pragma once
#include <optional>
#include <string>

struct RunResult {
    std::string output;
    std::optional<std::string> error;
};

RunResult run(const std::string& source);
