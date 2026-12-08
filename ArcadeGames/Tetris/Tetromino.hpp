
#pragma once

#include "Types.hpp"

#include <array>

namespace TetrisGame {

class Tetromino {
private:
    std::array<Position, 4> blocks;
    Position origin;
    ShapeType type;

public:
    Tetromino(ShapeType type);

    void move(Direction direction);

    std::array<Position, 4> getAbsolutePositions() const;

    void rotate();

    ShapeType getType() const;
};

}
