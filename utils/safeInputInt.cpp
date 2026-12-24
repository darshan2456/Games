#include <iostream>
#include <sstream>
#include <string>

#include "safeInput.hpp"
#include "readPromptLine.hpp"

int safeInputInt(int& input, const std::string& prompt, int min, int max)
{

    std::string line;

    if (!readPromptLine(line, prompt)) {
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
        std::cout << "\nValue must be between "
                  << min << " and " << max << ".\n\n";

        return 0;
    }

    input = val;

    return 1;
}
