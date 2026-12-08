#pragma once


namespace TetrisGame {

struct Position{
    int x;
    int y;
};

enum class ShapeType{
    I, O, T, L, J, S, Z
};

enum class Direction{
    LEFT,
    RIGHT,
    DOWN
};

}
