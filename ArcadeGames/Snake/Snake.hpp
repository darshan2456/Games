#pragma once

#include "../../utils/direction.hpp"
#include "../../utils/position.hpp"
#include <deque>

namespace SnakeGame {

class Snake {
private:
    std::deque<utils::Position> body;
    utils::Direction direction;

public:
    Snake();

    void move(bool shouldGrow = false);
    void changeDirection(utils::Direction newDirection);
    [[nodiscard]] bool checkSelfCollision() const;
    void reset();

    [[nodiscard]] const std::deque<utils::Position>& getBody() const;
};

}
