#include "Board.hpp"
#include <algorithm>
#include <array>
#include <iostream>

namespace ConnectFourGame {

Board::Board() { reset(); }

void Board::reset()
{
    lastPlacedColumn = -1;
    lastPlacedRow = -1;

    std::array<char, COLUMNS> dummy { };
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

    if (col < 0 || col >= COLUMNS) {
        return false;
    }

    for (int i = ROWS - 1; i >= 0; i--) {
        if (grid[i][col] == ' ') {
            grid[i][col] = symbol;

            lastPlacedColumn = col;
            lastPlacedRow = i;
            return true;
        }
    }

    return false;
}

// helper function for checkWin
int Board::countConnected(int row, int col, int dr, int dc) const
{
    if (row < 0 || row >= ROWS || col < 0 || col >= COLUMNS) {
        return 0;
    }

    int counter = 0;
    const char symbol = grid[row][col];

    while (true) {
        const int nextRow = row + dr;
        const int nextCol = col + dc;

        if (nextRow < 0 || nextRow >= ROWS || nextCol < 0 || nextCol >= COLUMNS) {
            break;
        }

        if (grid[nextRow][nextCol] != symbol) {
            break;
        }

        row = nextRow;
        col = nextCol;
        counter++;
    }

    return counter;
}

char Board::checkWin() const
{
    // case1 = north + south
    // case 2 = east + west
    // case 3 = southeast + northwest
    // case 4 = southwest + northeast

    if (lastPlacedRow == -1 || lastPlacedColumn == -1) {
        return ' ';
    }

    const char symbol = grid[lastPlacedRow][lastPlacedColumn];

    const int north = countConnected(lastPlacedRow, lastPlacedColumn, -1, 0);
    const int south = countConnected(lastPlacedRow, lastPlacedColumn, 1, 0);

    const int case1 = 1 + north + south;

    if (case1 >= 4) {
        return symbol;
    }

    const int east = countConnected(lastPlacedRow, lastPlacedColumn, 0, 1);
    const int west = countConnected(lastPlacedRow, lastPlacedColumn, 0, -1);

    const int case2 = 1 + east + west;

    if (case2 >= 4) {
        return symbol;
    }

    const int southeast = countConnected(lastPlacedRow, lastPlacedColumn, 1, 1);
    const int northwest = countConnected(lastPlacedRow, lastPlacedColumn, -1, -1);

    const int case3 = 1 + southeast + northwest;

    if (case3 >= 4) {
        return symbol;
    }

    const int southwest = countConnected(lastPlacedRow, lastPlacedColumn, 1, -1);
    const int northeast = countConnected(lastPlacedRow, lastPlacedColumn, -1, 1);

    const int case4 = 1 + southwest + northeast;

    if (case4 >= 4) {
        return symbol;
    }

    return ' ';
}

}
