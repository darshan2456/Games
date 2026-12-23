#include "safeInput.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

int safeInputInt(int& input, std::string_view prompt, int min, int max)
{

    std::cout << prompt;

    std::string line;

    if (!std::getline(std::cin, line)) {
        return INPUT_EOF_SIGNAL;
    }

    std::istringstream stream(line);

    int val;
    char extra_char;

    if (!(stream >> val) || (stream >> extra_char)) {
        std::cout << "\nOnly numbers are allowed.\n\n";
        return 0;
    }

    if (val == -1) {
        return INPUT_EXIT_SIGNAL;
    }

    if (val < min || val > max) {
        std::cout << "\nValue must be between " << min << " and " << max << ".\n\n";

        return 0;
    }

    input = val;

    return 1;
}

int safeInputString(std::string& input, std::string_view prompt, std::size_t max_length)
{

    std::cout << prompt;

    std::string line;

    if (!std::getline(std::cin, line)) {
        return INPUT_EOF_SIGNAL;
    }

    if (line.empty()) {
        std::cout << "\nInput cannot be empty.\n";
        return 0;
    }

    if (line.length() > max_length) {
        std::cout << "\nInput exceeds maximum length.\n";
        return 0;
    }

    if (line == "X") {
        return INPUT_EXIT_SIGNAL;
    }

    input = line;

    return 1;
}
