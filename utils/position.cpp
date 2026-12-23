#include "position.hpp"

namespace utils {

bool operator==(const Position& lhs, const Position& rhs)
{
    return lhs.x == rhs.x && lhs.y == rhs.y;
}

Position operator+(const Position& lhs, const Position& rhs)
{
    return { lhs.x + rhs.x, lhs.y + rhs.y };
}

} // namespace utils
