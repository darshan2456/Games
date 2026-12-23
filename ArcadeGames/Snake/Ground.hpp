#pragma once

#include "../../utils/rect.hpp"
#include "../../utils/vec2.hpp"

#include <deque>
#include <random>

namespace SnakeGame {

class Ground {
private:
    utils::Rect bounds;

    utils::Vec2 food;
    std::mt19937 rng;

public:
    explicit Ground(const utils::Rect& bounds);
    bool spawnFood(const std::deque<utils::Vec2>& snakeBody);

    [[nodiscard]] utils::Vec2 getFoodPosition() const;

    [[nodiscard]] const utils::Rect& getBounds() const;
};

}
