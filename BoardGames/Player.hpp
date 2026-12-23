#pragma once

#include <cstddef>
#include <string>
#include <string_view>

namespace BoardGames {

class Player {
public:
    static constexpr std::size_t MAX_NAME_LENGTH = 20;

private:
    std::string name;
    char symbol;

public:
    Player(std::string_view name, char symbol)
        : name(name)
        , symbol(symbol)
    {
    }

    [[nodiscard]] constexpr const std::string& getName() const { return name; }

    [[nodiscard]] constexpr char getSymbol() const { return symbol; }
};

} // namespace BoardGames
