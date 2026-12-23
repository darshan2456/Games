#pragma once

#include "../../utils/rect.hpp"
#include "../../utils/vec2.hpp"

#include <array>

namespace ConnectFourGame {

class Board {
public:
    static constexpr utils::Rect BOUNDS { { 0, 0 }, { 7, 6 } };

private:
    static constexpr int WINNING_LENGTH = 4;

    // outside the board, so no disc has been placed yet
    static constexpr utils::Vec2 NOT_PLACED { -1, -1 };

    std::array<std::array<char, BOUNDS.width()>, BOUNDS.height()> grid { };
    utils::Vec2 lastPlaced = NOT_PLACED;

    /// How many matching discs come right after the last placed one, going one way.
    [[nodiscard]] int countConnectedToLast(const utils::Vec2& step) const;

    /// How long the line through the last placed disc is, looking both ways.
    [[nodiscard]] int lineLengthThroughLast(const utils::Vec2& step) const;

public:
    Board();
    void display() const;
    bool dropDisk(int col, char symbol);
    [[nodiscard]] bool isFull() const;
    [[nodiscard]] char checkWin() const;
    void reset();
};

}
