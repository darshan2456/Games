
#include "Ground.hpp"
#include "../../utils/rect.hpp"
#include "../../utils/vec2.hpp"

#include <algorithm>
#include <cstddef>
#include <deque>
#include <random>
#include <stdexcept>
#include <vector>

namespace SnakeGame {

Ground::Ground(const utils::Rect& bounds)
    : bounds(bounds)
    , food { 0, 0 }
    , rng(std::random_device { }())
{

    if (bounds.width() <= 0 || bounds.height() <= 0) {
        throw std::invalid_argument("Ground dimensions must be positive");
    }
}

bool Ground::spawnFood(const std::deque<utils::Vec2>& snakeBody)
{
    std::vector<utils::Vec2> availableCells;

    // Find every cell that isn't occupied by the snake.
    for (int y = 0; y < bounds.height(); y++) {
        for (int x = 0; x < bounds.width(); x++) {

            const utils::Vec2 candidate = bounds.topLeft() + utils::Vec2 { x, y };

            const bool occupied
                = std::find(snakeBody.begin(), snakeBody.end(), candidate) != snakeBody.end();

            if (!occupied) {
                availableCells.push_back(candidate);
            }
        }
    }

    // No available cells means the board is full.
    if (availableCells.empty()) {
        return false;
    }

    // Select a random available cell.
    std::uniform_int_distribution<std::size_t> distribution(0, availableCells.size() - 1);

    food = availableCells[distribution(rng)];

    return true;
}

utils::Vec2 Ground::getFoodPosition() const { return food; }

const utils::Rect& Ground::getBounds() const { return bounds; }

}
