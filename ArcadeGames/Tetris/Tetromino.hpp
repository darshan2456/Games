
#pragma once

#include "../../utils/direction.hpp"
#include "../../utils/position.hpp"
#include "Types.hpp"

#include <array>

namespace TetrisGame {

class Tetromino {
private:
    // The middle of the grid.
    static constexpr int SPAWN_COLUMN = 7;

    std::array<utils::Position, 4> blocks { };
    utils::Position origin;
    ShapeType type;

public:
    explicit Tetromino(ShapeType type);

    void move(utils::Direction direction);

    [[nodiscard]] std::array<utils::Position, 4> getAbsolutePositions() const;

    void rotate();

    [[nodiscard]] ShapeType getType() const;
};

}
