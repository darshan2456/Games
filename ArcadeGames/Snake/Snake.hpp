#pragma once

#include "../../utils/direction.hpp"
#include "../../utils/vec2.hpp"
#include <deque>

namespace SnakeGame {

class Snake {
private:
    std::deque<utils::Vec2> body;
    utils::Direction direction;

public:
    Snake();

    void move(bool shouldGrow = false);
    void changeDirection(utils::Direction newDirection);
    [[nodiscard]] bool checkSelfCollision() const;
    void reset();

    [[nodiscard]] const std::deque<utils::Vec2>& getBody() const;
};

}
