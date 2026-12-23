#pragma once

#include "../../utils/rect.hpp"
#include "../../utils/vec2.hpp"

#include <array>

namespace TicTacToeGame {

class Board {
private:
    static constexpr utils::Rect BOUNDS { { 0, 0 }, { 3, 3 } };

    std::array<std::array<char, BOUNDS.width()>, BOUNDS.height()> grid { };

public:
    Board();

    // board operations
    void display() const;
    bool makeMove(const utils::Vec2& cell, char symbol);
    [[nodiscard]] bool checkWinner(char symbol) const;
    [[nodiscard]] bool isFull() const;
    void reset();
};

}
