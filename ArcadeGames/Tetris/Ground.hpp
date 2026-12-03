#pragma once

#include "Types.hpp"
#include "Tetromino.hpp"


constexpr int GRID_WIDTH=10;
constexpr int GRID_HEIGHT=20;

class Ground{
    private:

        std::array<std::array<int, GRID_WIDTH>, GRID_HEIGHT> grid{};


    public:
        Ground();

        bool isValidPosition(const Tetromino& piece) const;

        void lockPiece(const Tetromino& piece);

        int clearCompletedRows();

};
