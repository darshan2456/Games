#pragma once

#include "vec2.hpp"

namespace utils {

class Rect {
private:
    Vec2 origin;
    Vec2 dimensions;

public:
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    constexpr Rect(const Vec2& topLeft, const Vec2& dimensions)
        : origin(topLeft)
        , dimensions(dimensions)
    {
    }

    [[nodiscard]] constexpr int width() const { return dimensions.x; }

    [[nodiscard]] constexpr int height() const { return dimensions.y; }

    // The corners are the last cells inside the Rect, so contains() is true for all four.
    [[nodiscard]] constexpr Vec2 topLeft() const { return origin; }

    [[nodiscard]] constexpr Vec2 topRight() const { return { origin.x + width() - 1, origin.y }; }

    [[nodiscard]] constexpr Vec2 bottomLeft() const
    {
        return { origin.x, origin.y + height() - 1 };
    }

    [[nodiscard]] constexpr Vec2 bottomRight() const
    {
        return { origin.x + width() - 1, origin.y + height() - 1 };
    }

    [[nodiscard]] constexpr bool contains(const Vec2& point) const
    {
        return point.x >= topLeft().x && point.x <= bottomRight().x && point.y >= topLeft().y
            && point.y <= bottomRight().y;
    }
};

} // namespace utils
