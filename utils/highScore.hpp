#pragma once

#include <string>

int getHighScore(const std::string& gameName);
bool updateHighScore(const std::string& gameName, int newScore);