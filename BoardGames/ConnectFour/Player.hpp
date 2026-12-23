#pragma once

#include <string>
#include <string_view>

namespace ConnectFourGame {

class Player {
private:
    std::string name;
    char symbol;

public:
    Player(std::string_view name, char symbol);
    std::string_view getName() const;
    char getSymbol() const;
};

}
