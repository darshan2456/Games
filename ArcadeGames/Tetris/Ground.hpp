#pragma once

#include "Tetromino.hpp"
#include "Types.hpp"
#include <array>

namespace TetrisGame {

constexpr int GRID_WIDTH = 15;
constexpr int GRID_HEIGHT = 30;

class Ground {
private:
    std::array<std::array<int, GRID_WIDTH>, GRID_HEIGHT> grid { };

public:
    Ground();

    [[nodiscard]] bool isValidPosition(const Tetromino& piece) const;

    void lockPiece(const Tetromino& piece);

    int clearCompletedRows();

    [[nodiscard]] const std::array<std::array<int, GRID_WIDTH>, GRID_HEIGHT>& getGrid() const;
};

}
