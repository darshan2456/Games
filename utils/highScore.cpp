#include <fstream>
#include <map>
#include <sstream>
#include <string>

#include "highScore.hpp"

namespace {

constexpr const char* HIGH_SCORE_FILE = "utils/highScore.txt";

std::map<std::string, int> loadAllHighScores() {
    std::map<std::string, int> scores;
    std::ifstream inFile(HIGH_SCORE_FILE);

    if (!inFile.is_open()) {
        return scores;
    }

    std::string line;
    while (std::getline(inFile, line)) {
        std::istringstream stream(line);
        std::string name;
        int score = 0;
        char extraChar = 0;

        if ((stream >> name >> score) && !(stream >> extraChar) && score >= 0) {
            scores[name] = score;
        }
    }

    return scores;
}

} // namespace

int getHighScore(const std::string& gameName) {
    auto scores = loadAllHighScores();
    auto it = scores.find(gameName);

    if (it == scores.end()) {
        return 0;
    }

    return it->second;
}

bool updateHighScore(const std::string& gameName, int newScore) {
    auto scores = loadAllHighScores();
    auto it = scores.find(gameName);
    int currentHighScore = (it != scores.end()) ? it->second : 0;

    if (newScore <= currentHighScore) {
        return false;
    }

    scores[gameName] = newScore;

    std::ofstream outFile(HIGH_SCORE_FILE, std::ios::trunc);
    if (!outFile.is_open()) {
        return false;
    }

    for (const auto& [name, score] : scores) {
        outFile << name << ' ' << score << '\n';
    }

    return outFile.good();
}
