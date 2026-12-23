#include "Player.hpp"
#include <string_view>

namespace ConnectFourGame {

Player::Player(std::string_view name, char symbol)
{
    this->name = name;
    this->symbol = symbol;
}

// getter functions for getting name and symbol

std::string_view Player::getName() const { return name; }

char Player::getSymbol() const { return symbol; }

}
