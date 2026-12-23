#pragma once

namespace utils {

struct Vec2 {
    int x;
    int y;
};

constexpr bool operator==(const Vec2& lhs, const Vec2& rhs)
{
    return lhs.x == rhs.x && lhs.y == rhs.y;
}

constexpr Vec2 operator+(const Vec2& lhs, const Vec2& rhs)
{
    return { lhs.x + rhs.x, lhs.y + rhs.y };
}

/// The same offset the other way, e.g. -{ 1, -1 } is { -1, 1 }.
constexpr Vec2 operator-(const Vec2& vec) { return { -vec.x, -vec.y }; }

} // namespace utils
