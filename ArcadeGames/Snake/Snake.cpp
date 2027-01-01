#include "Snake.hpp"
#include "Position.hpp"
#include <cstddef>
#include <deque>


namespace SnakeGame {


Snake::Snake(){
    reset();
}

void Snake::move(bool shouldGrow){
    Position newhead=body.front();

    switch (direction) {
        case Direction::UP:
            newhead.y--;
            break;
        case Direction::DOWN:
            newhead.y++;
            break;
        case Direction::LEFT:
            newhead.x--;
            break;
        case Direction::RIGHT:
            newhead.x++;
            break;
    }

    body.push_front(newhead);

    if(!shouldGrow){
        body.pop_back();
    }

    lastMovedDirection=direction;
}

void Snake::changeDirection(Direction newDirection){

    //compare with the last direction the snake moved, not the last key pressed,
    //so two quick turns between moves can't reverse it
    if ((lastMovedDirection == Direction::UP && newDirection == Direction::DOWN) ||
        (lastMovedDirection == Direction::DOWN && newDirection == Direction::UP) ||
        (lastMovedDirection == Direction::LEFT && newDirection == Direction::RIGHT) ||
        (lastMovedDirection == Direction::RIGHT && newDirection == Direction::LEFT)) {
        return;
    }

    direction=newDirection;
}

bool Snake::checkSelfCollision() const{
    const Position& head=body.front();

    //start from index 1 because 0 index is the head itself
    for(int i=1;i<body.size();i++){
        if(head.x==body[i].x && head.y==body[i].y){
            return true;
        }
    }

    return false;
}

void Snake::reset(){
    body.clear();

    body.push_back({10,10});
    body.push_back({9,10});
    body.push_back({8,10});

    direction=Direction::RIGHT;
    lastMovedDirection=Direction::RIGHT;
}

const std::deque<Position>& Snake::getBody() const{
    return body;
}


}
