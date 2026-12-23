#pragma once

#include <array>

namespace ConnectFourGame {

class Board {
public:
    static constexpr int ROWS = 6;
    static constexpr int COLUMNS = 7;

private:
    std::array<std::array<char, COLUMNS>, ROWS> grid { };
    int lastPlacedRow = -1;
    int lastPlacedColumn = -1;

    [[nodiscard]] int countConnected(int row, int col, int dr, int dc) const;

public:
    Board();
    void display() const;
    bool dropDisk(int col, char symbol);
    [[nodiscard]] bool isFull() const;
    [[nodiscard]] char checkWin() const;
    void reset();
};

}
