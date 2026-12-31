#pragma once

#include <string>

int getHighScore(const std::string& filePath);
bool updateHighScore(const std::string& filePath, int newScore);