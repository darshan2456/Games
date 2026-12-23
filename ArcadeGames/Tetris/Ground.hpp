#pragma once

#include "../../utils/rect.hpp"
#include "Tetromino.hpp"
#include "Types.hpp"
#include <array>

namespace TetrisGame {

constexpr utils::Rect GRID_BOUNDS { { 0, 0 }, { 15, 30 } };

class Ground {
private:
    std::array<std::array<int, GRID_BOUNDS.width()>, GRID_BOUNDS.height()> grid { };

public:
    Ground();

    [[nodiscard]] bool isValidPosition(const Tetromino& piece) const;

    void lockPiece(const Tetromino& piece);

    int clearCompletedRows();

    [[nodiscard]] const std::array<std::array<int, GRID_BOUNDS.width()>, GRID_BOUNDS.height()>&
    getGrid() const;
};

}
