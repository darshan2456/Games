#pragma once

#include "../../utils/vec2.hpp"
#include <deque>

namespace SnakeGame {

class Snake {
private:
    std::deque<utils::Vec2> body;
    utils::Vec2 direction;

public:
    Snake();

    void move(bool shouldGrow = false);
    void changeDirection(const utils::Vec2& newDirection);
    [[nodiscard]] bool checkSelfCollision() const;
    void reset();

    [[nodiscard]] const std::deque<utils::Vec2>& getBody() const;
};

}
