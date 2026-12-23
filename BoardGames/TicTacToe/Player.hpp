#pragma once

#include <string>
#include <string_view>

namespace TicTacToeGame {

class Player {
private:
    std::string name;
    char symbol;

public:
    Player(std::string_view name, char symbol);
    // getter methods
    std::string_view getName() const;
    char getSymbol() const;
};

}
