#include "Board.hpp"
#include "../../utils/vec2.hpp"
#include <algorithm>
#include <array>
#include <iostream>

namespace ConnectFourGame {

Board::Board() { reset(); }

void Board::reset()
{
    lastPlaced = NOT_PLACED;

    std::array<char, BOUNDS.width()> dummy { };
    dummy.fill(' ');

    grid.fill(dummy);
}

void Board::display() const
{

    std::cout << "\n    0   1   2   3   4   5   6\n";
    std::cout << "  -----------------------------\n";

    for (const auto& row : grid) {
        std::cout << "  ";

        for (const auto& cell : row) {

            if (cell == 'R') {
                std::cout << "| \033[31mO\033[0m ";
            } else if (cell == 'Y') {
                std::cout << "| \033[33mO\033[0m ";
            } else {
                std::cout << "|   ";
            }
        }

        std::cout << "|\n";
        std::cout << "  -----------------------------\n";
    }
}

bool Board::isFull() const
{
    // the board is full when the top row has no empty cell
    return std::find(grid[0].begin(), grid[0].end(), ' ') == grid[0].end();
}

bool Board::dropDisk(int col, char symbol)
{

    if (col < 0 || col >= BOUNDS.width()) {
        return false;
    }

    for (int i = BOUNDS.height() - 1; i >= 0; i--) {
        if (grid[i][col] == ' ') {
            grid[i][col] = symbol;

            lastPlaced = { col, i };
            return true;
        }
    }

    return false;
}

int Board::countConnectedToLast(const utils::Vec2& step) const
{
    const char symbol = grid[lastPlaced.y][lastPlaced.x];

    int count = 0;

    for (utils::Vec2 next = lastPlaced + step;
        BOUNDS.contains(next) && grid[next.y][next.x] == symbol; next = next + step) {
        count++;
    }

    return count;
}

int Board::lineLengthThroughLast(const utils::Vec2& step) const
{
    return 1 + countConnectedToLast(step) + countConnectedToLast(-step);
}

char Board::checkWin() const
{
    if (lastPlaced == NOT_PLACED) {
        return ' ';
    }

    const bool won = lineLengthThroughLast(utils::Vec2::EAST) >= WINNING_LENGTH
        || lineLengthThroughLast(utils::Vec2::SOUTH) >= WINNING_LENGTH
        || lineLengthThroughLast(utils::Vec2::SOUTH_EAST) >= WINNING_LENGTH
        || lineLengthThroughLast(utils::Vec2::NORTH_EAST) >= WINNING_LENGTH;

    return won ? grid[lastPlaced.y][lastPlaced.x] : ' ';
}

}
