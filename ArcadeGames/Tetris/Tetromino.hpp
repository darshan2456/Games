
#pragma once

#include "../../utils/vec2.hpp"
#include "Types.hpp"

#include <array>

namespace TetrisGame {

class Tetromino {
private:
    // The middle of the grid.
    static constexpr int SPAWN_COLUMN = 7;

    std::array<utils::Vec2, 4> blocks { };
    utils::Vec2 origin;
    ShapeType type;

public:
    explicit Tetromino(ShapeType type);

    void move(const utils::Vec2& direction);

    [[nodiscard]] std::array<utils::Vec2, 4> getAbsolutePositions() const;

    void rotate();

    [[nodiscard]] ShapeType getType() const;
};

}
