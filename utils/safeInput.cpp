#include "safeInput.hpp"

#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

int safeInputInt(std::string_view prompt, int min, int max)
{

    std::cout << prompt;

    std::string line;

    if (!std::getline(std::cin, line)) {
        throw InputEof();
    }

    std::istringstream stream(line);

    int val = 0;
    char extra_char = '\0';

    if (!(stream >> val) || (stream >> extra_char)) {
        throw InvalidInput("Only numbers are allowed.");
    }

    if (val == -1) {
        throw InputExit();
    }

    if (val < min || val > max) {
        throw InvalidInput(
            "Value must be between " + std::to_string(min) + " and " + std::to_string(max) + ".");
    }

    return val;
}

std::string safeInputString(std::string_view prompt, std::size_t max_length)
{

    std::cout << prompt;

    std::string line;

    if (!std::getline(std::cin, line)) {
        throw InputEof();
    }

    if (line.empty()) {
        throw InvalidInput("Input cannot be empty.");
    }

    if (line.length() > max_length) {
        throw InvalidInput("Input exceeds maximum length.");
    }

    if (line == "X") {
        throw InputExit();
    }

    return line;
}
