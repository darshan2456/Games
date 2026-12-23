#pragma once

namespace utils {

struct Position {
    int x;
    int y;
};

bool operator==(const Position& lhs, const Position& rhs);
Position operator+(const Position& lhs, const Position& rhs);

} // namespace utils
