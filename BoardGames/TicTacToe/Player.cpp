#include <string_view>

#include "Player.hpp"

namespace TicTacToeGame {

Player::Player(std::string_view name, char symbol)
{
    this->name = name;
    this->symbol = symbol;
}

// getter functions for name and symbol

std::string_view Player::getName() const { return name; }

char Player::getSymbol() const { return symbol; }

}
