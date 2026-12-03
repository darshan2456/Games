#pragma once

#include "Ground.hpp"
#include "Tetromino.hpp"
#include "Types.hpp"
#include <random>

class Tetris{
    private:

        static constexpr int CELL_SIZE = 25;
        static constexpr double FALL_INTERVAL = 0.5;

        Ground ground;

        std::mt19937 rng;
        Tetromino currentPiece;

        bool gameOver;
        int score;

        double lastFallTime;

        Tetromino generatePiece();

        bool tryMove(Direction direction);

        bool update();
        void draw();

    public:

        Tetris();
        void run();
};
