#include <fstream>
#include <sstream>
#include <string>

#include "highScore.hpp"

int getHighScore (const std::string & filePath) {
    std::ifstream inFile(filePath);
    if (!inFile.is_open()){
        return 0;
    }

    std::string line;
    if (!std::getline(inFile, line)){
        return 0;
    }

    std::istringstream stream(line);
    int score = 0;
    char extraChar = 0;
    if (!(stream >> score) || (stream >> extraChar) || score < 0){
        return 0;
    }

    return score;
}

bool updateHighScore(const std::string & filePath, int newScore){
    int currentHighScore = getHighScore(filePath);
    if(newScore <= currentHighScore) {
        return false;
    }

    std::ofstream outFile(filePath, std::ios::trunc);
    if (!outFile.is_open()){
        return false;
    }

    outFile << newScore << '\n';
    return outFile.good();
}