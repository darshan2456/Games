#pragma once

#include "Ground.hpp"
#include "Tetromino.hpp"
#include "Types.hpp"
#include <random>

namespace TetrisGame {

class Tetris{
    private:

        static constexpr int CELL_SIZE = 20;
        static constexpr double FALL_INTERVAL = 0.2;

        Ground ground;

        std::mt19937 rng;
        Tetromino currentPiece;

        bool gameOver;
        int score;
        int highScore;
        static constexpr const char* HIGH_SCORE_FILE = "ArcadeGames/Tetris/highScore.txt";

        double lastFallTime;

        Tetromino generatePiece();

        bool tryMove(Direction direction);
        bool tryRotate();
        bool update();
        void draw();

    public:

        Tetris();
        void run();
};

}
