#include "Tetromino.hpp"
#include "Types.hpp"
#include <array>

namespace TetrisGame {

Tetromino::Tetromino(ShapeType type)
    : type(type), origin{7, 0} {

    switch (type) {

        case ShapeType::I:
            blocks = {{
                {0, 0},
                {1, 0},
                {2, 0},
                {3, 0}
            }};
            break;

        case ShapeType::O:
            blocks = {{
                {0, 0},
                {1, 0},
                {0, 1},
                {1, 1}
            }};
            break;

        case ShapeType::T:
            blocks = {{
                {0, 0},
                {1, 0},
                {2, 0},
                {1, 1}
            }};
            break;

        case ShapeType::L:
            blocks = {{
                {0, 0},
                {0, 1},
                {0, 2},
                {1, 2}
            }};
            break;

        case ShapeType::J:
            blocks = {{
                {1, 0},
                {1, 1},
                {1, 2},
                {0, 2}
            }};
            break;

    }
}


void Tetromino::move(Direction direction){
    switch(direction){
        case Direction::LEFT:
            --origin.x;
            break;
        case Direction::RIGHT:
            ++origin.x;
            break;
        case Direction::DOWN:
            ++origin.y;
            break;
    }
}


std::array<Position, 4> Tetromino::getAbsolutePositions() const{
    std::array<Position, 4> positions;

       for (int i = 0; i < 4; ++i) {
           positions[i] = {
               origin.x + blocks[i].x,
               origin.y + blocks[i].y
           };
       }

       return positions;
}


void Tetromino::rotate(){

    //block shape doesnt need rotation;
    if(type==ShapeType::O){
        return;
    }

    //rotate every relative block co-ordinate
    for(auto& block:blocks){
        int oldx=block.x;
        block.x=block.y;
        block.y=oldx;
    }

    //find minimum co-ordinates after rotation
    int minx=blocks[0].x;
    int miny=blocks[0].y;

    for(const auto& block:blocks){
        minx=std::min(minx, block.x);
        miny=std::min(miny, block.y);
    }

    //normalize co-ordinates
    for(auto& block:blocks){
        block.x-=minx;
        block.y-=miny;
    }
}


ShapeType Tetromino::getType() const {
    return type;
}

}
