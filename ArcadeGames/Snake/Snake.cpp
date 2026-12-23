#include "Snake.hpp"
#include "../../utils/direction.hpp"
#include "../../utils/position.hpp"
#include <algorithm>
#include <deque>

namespace SnakeGame {

Snake::Snake()
    : direction(utils::Direction::RIGHT)
{
    reset();
}

void Snake::move(bool shouldGrow)
{
    const utils::Position newhead = body.front() + utils::Position(direction);

    body.push_front(newhead);

    if (!shouldGrow) {
        body.pop_back();
    }
}

void Snake::changeDirection(utils::Direction newDirection)
{

    // prevents snake from reversing direction directly
    if (newDirection == -direction) {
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

    // NOLINTBEGIN(*-magic-numbers)
    body.push_back({ 10, 10 });
    body.push_back({ 9, 10 });
    body.push_back({ 8, 10 });
    // NOLINTEND(*-magic-numbers)

    direction = utils::Direction::RIGHT;
}

const std::deque<utils::Position>& Snake::getBody() const { return body; }

}
