#pragma once

#include "../../utils/position.hpp"
#include <deque>

namespace SnakeGame {

enum class Direction { UP, DOWN, LEFT, RIGHT };

class Snake {
private:
    std::deque<utils::Position> body;
    Direction direction;

public:
    Snake();

    void move(bool shouldGrow = false);
    void changeDirection(Direction newDirection);
    bool checkSelfCollision() const;
    void reset();

    const std::deque<utils::Position>& getBody() const;
};

}
