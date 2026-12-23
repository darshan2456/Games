#pragma once

#include "position.hpp"

#include <cstdint>

namespace utils {

class Direction {
public:
    static const Direction UP;
    static const Direction DOWN;
    static const Direction LEFT;
    static const Direction RIGHT;

    /// The opposite direction, e.g. -LEFT is RIGHT.
    constexpr Direction operator-() const
    {
        switch (type) {
        case Type::UP:
            return DOWN;
        case Type::DOWN:
            return UP;
        case Type::LEFT:
            return RIGHT;
        case Type::RIGHT:
            return LEFT;
        }

        // never reached, but GCC warns without it
        return *this;
    }

    /// One step in this direction, e.g. LEFT is { -1, 0 }.
    explicit constexpr operator Position() const
    {
        switch (type) {
        case Type::UP:
            return { 0, -1 };
        case Type::DOWN:
            return { 0, 1 };
        case Type::LEFT:
            return { -1, 0 };
        case Type::RIGHT:
            return { 1, 0 };
        }

        // never reached, but GCC warns without it
        return { 0, 0 };
    }

    constexpr bool operator==(const Direction& other) const { return type == other.type; }

private:
    enum class Type : std::uint8_t { UP, DOWN, LEFT, RIGHT };

    Type type;

    explicit constexpr Direction(Type type)
        : type(type)
    {
    }
};

inline constexpr Direction Direction::UP { Type::UP };
inline constexpr Direction Direction::DOWN { Type::DOWN };
inline constexpr Direction Direction::LEFT { Type::LEFT };
inline constexpr Direction Direction::RIGHT { Type::RIGHT };

} // namespace utils
