#pragma once

#include <string>
#include <string_view>

namespace BoardGames {

class Player {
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
