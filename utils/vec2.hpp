#pragma once

namespace utils {

struct Vec2 {
    int x;
    int y;

    // One step each way. y grows downward, so north is -1.
    static const Vec2 NORTH;
    static const Vec2 NORTH_EAST;
    static const Vec2 EAST;
    static const Vec2 SOUTH_EAST;
    static const Vec2 SOUTH;
    static const Vec2 SOUTH_WEST;
    static const Vec2 WEST;
    static const Vec2 NORTH_WEST;
};

inline constexpr Vec2 Vec2::NORTH { 0, -1 };
inline constexpr Vec2 Vec2::NORTH_EAST { 1, -1 };
inline constexpr Vec2 Vec2::EAST { 1, 0 };
inline constexpr Vec2 Vec2::SOUTH_EAST { 1, 1 };
inline constexpr Vec2 Vec2::SOUTH { 0, 1 };
inline constexpr Vec2 Vec2::SOUTH_WEST { -1, 1 };
inline constexpr Vec2 Vec2::WEST { -1, 0 };
inline constexpr Vec2 Vec2::NORTH_WEST { -1, -1 };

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
