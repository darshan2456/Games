#pragma once

#include "../../utils/position.hpp"

#include <deque>
#include <random>

namespace SnakeGame {

class Ground {
private:
    int columns;
    int rows;

    utils::Position food;
    std::mt19937 rng;

public:
    Ground(int columns = 40, int rows = 30);
    bool spawnFood(const std::deque<utils::Position>& snakeBody);

    utils::Position getFoodPosition() const;

    int getColumns() const;
    int getRows() const;

    bool isInside(utils::Position position) const;
};

}
