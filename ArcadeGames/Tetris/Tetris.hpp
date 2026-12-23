#pragma once

#include "../../utils/direction.hpp"
#include "Ground.hpp"
#include "Tetromino.hpp"
#include "Types.hpp"
#include <random>

namespace TetrisGame {

class Tetris {
private:
    static constexpr int CELL_SIZE = 20;
    static constexpr int POINTS_PER_ROW = 100;
    static constexpr double FALL_INTERVAL = 0.2;

    Ground ground;

    std::mt19937 rng;
    Tetromino currentPiece;

    bool gameOver = false;
    int score = 0;

    double lastFallTime = 0.0;

    Tetromino generatePiece();

    bool tryMove(utils::Direction direction);
    bool tryRotate();
    bool update();
    void draw();

public:
    Tetris();
    void run();
};

}
