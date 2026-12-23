#include "Ground.hpp"
#include "../../utils/position.hpp"
#include <array>
#include <iostream>

namespace TetrisGame {

Ground::Ground() = default;

bool Ground::isValidPosition(const Tetromino& piece) const
{
    auto positions = piece.getAbsolutePositions();

    for (const utils::Position& block : positions) {
        if (block.x < 0 || block.x >= GRID_WIDTH) {
            return false;
        }

        if (block.y >= GRID_HEIGHT) {
            return false;
        }

        if (block.y < 0) {
            continue;
        }

        if (grid[block.y][block.x] != 0) {
            return false;
        }
    }

    return true;
}

void Ground::lockPiece(const Tetromino& piece)
{
    auto positions = piece.getAbsolutePositions();

    for (const utils::Position& block : positions) {
        if (block.y >= 0 && block.y < GRID_HEIGHT && block.x >= 0 && block.x < GRID_WIDTH) {
            grid[block.y][block.x] = 1;
        }
    }
}

int Ground::clearCompletedRows()
{
    int clearedRows = 0;

    for (int row = GRID_HEIGHT - 1; row >= 0; --row) {

        bool complete = true;

        for (int col = 0; col < GRID_WIDTH; ++col) {
            if (grid[row][col] == 0) {
                complete = false;
                break;
            }
        }

        if (complete) {
            ++clearedRows;

            // Shift all rows above downward
            for (int r = row; r > 0; --r) {
                grid[r] = grid[r - 1];
            }

            grid[0].fill(0);

            // Check this same row again
            ++row;
        }
    }

    return clearedRows;
}

const std::array<std::array<int, GRID_WIDTH>, GRID_HEIGHT>& Ground::getGrid() const { return grid; }

}
