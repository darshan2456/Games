#include "Ground.hpp"
#include "../../utils/position.hpp"
#include "Tetromino.hpp"
#include <algorithm>
#include <array>

namespace TetrisGame {

Ground::Ground() = default;

bool Ground::isValidPosition(const Tetromino& piece) const
{
    const auto positions = piece.getAbsolutePositions();

    return std::all_of(positions.begin(), positions.end(), [this](const utils::Position& block) {
        const bool insideWalls = block.x >= 0 && block.x < GRID_WIDTH && block.y < GRID_HEIGHT;

        // blocks above the top of the grid have nothing to hit yet
        return insideWalls && (block.y < 0 || grid[block.y][block.x] == 0);
    });
}

void Ground::lockPiece(const Tetromino& piece)
{
    const auto positions = piece.getAbsolutePositions();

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

        // a row is complete when it has no empty cell
        const bool complete = std::find(grid[row].begin(), grid[row].end(), 0) == grid[row].end();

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
