#include "Snake.hpp"
#include "../../utils/position.hpp"
#include <algorithm>
#include <deque>

namespace SnakeGame {

Snake::Snake() { reset(); }

void Snake::move(bool shouldGrow)
{
    utils::Position newhead = body.front();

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

    if (!shouldGrow) {
        body.pop_back();
    }
}

void Snake::changeDirection(Direction newDirection)
{

    // prevents snake from reversing direction directly
    if ((direction == Direction::UP && newDirection == Direction::DOWN)
        || (direction == Direction::DOWN && newDirection == Direction::UP)
        || (direction == Direction::LEFT && newDirection == Direction::RIGHT)
        || (direction == Direction::RIGHT && newDirection == Direction::LEFT)) {
        return;
    }

    direction = newDirection;
}

bool Snake::checkSelfCollision() const
{
    // skip the first segment because it is the head itself
    return std::find(body.begin() + 1, body.end(), body.front()) != body.end();
}

void Snake::reset()
{
    body.clear();

    body.push_back({ 10, 10 });
    body.push_back({ 9, 10 });
    body.push_back({ 8, 10 });

    direction = Direction::RIGHT;
}

const std::deque<utils::Position>& Snake::getBody() const { return body; }

}
