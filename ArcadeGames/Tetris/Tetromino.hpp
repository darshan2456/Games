
#pragma once

#include "../../utils/position.hpp"
#include "Types.hpp"

#include <array>

namespace TetrisGame {

class Tetromino {
private:
    std::array<utils::Position, 4> blocks;
    utils::Position origin;
    ShapeType type;

public:
    Tetromino(ShapeType type);

    void move(Direction direction);

    std::array<utils::Position, 4> getAbsolutePositions() const;

    void rotate();

    ShapeType getType() const;
};

}
