#pragma once

#include "Board.hpp"
#include "BoardGames/Player.hpp"

namespace ConnectFourGame {

class ConnectFour {
private:
    Board board;
    BoardGames::Player player1;
    BoardGames::Player player2;

public:
    ConnectFour();
    void startGame();
    void displayInstructions();
    bool getPlayerNames();
    void playMultiplayer();
    void playComputer();
};

}
