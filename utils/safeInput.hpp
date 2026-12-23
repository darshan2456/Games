#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>

// The line was rejected; what() says why.
class InvalidInput : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

/// No more input is coming for this stage.
class InputAborted : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// The user asked to leave the current stage.
class InputExit : public InputAborted {
public:
    InputExit()
        : InputAborted("Exit requested.")
    {
    }
};

// Standard input was closed.
class InputEof : public InputAborted {
public:
    InputEof()
        : InputAborted("Input closed.")
    {
    }
};

int safeInputInt(std::string_view prompt, int min, int max);
std::string safeInputString(std::string_view prompt, std::size_t max_length = 20);
