#pragma once

#include <cstddef>
#include <string>
#include <string_view>

#define INPUT_EXIT_SIGNAL -11
#define INPUT_EOF_SIGNAL -12

int safeInputInt(int& input, std::string_view prompt, int min, int max);
int safeInputString(std::string& input, std::string_view prompt, std::size_t max_length = 20);
