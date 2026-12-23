#pragma once

#include "../../utils/position.hpp"
#include "Ground.hpp"
#include "Snake.hpp"

namespace SnakeGame {

class Game {
private:
    static constexpr int COLUMNS = 40;
    static constexpr int ROWS = 30;
    static constexpr int CELL_SIZE = 20;
    static constexpr int POINTS_PER_FOOD = 10;
    static constexpr double MOVE_INTERVAL = 0.20;

    Ground ground;
    Snake snake;

    bool gameOver = false;
    int score = 0;

    double lastMoveTime = 0.0;

    void handleInput();
    void update();
    void draw();

public:
    Game();
    void run();
};

}
