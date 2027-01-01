#pragma once

#include "Position.hpp"
#include "Ground.hpp"
#include "Snake.hpp"

namespace SnakeGame {

class Game{
    private:
        static constexpr int CELL_SIZE=20;
        static constexpr double MOVE_INTERVAL=0.20;

        Ground ground;
        Snake snake;

        bool gameOver;
        bool shouldExit;
        int score;
        int highScore;
        static constexpr const char* GAME_NAME = "snake";

        double lastMoveTime;

        void handleInput();
        void update();
        void draw();
        void resetGame();

    public:

        Game();
        void run();
};

}
