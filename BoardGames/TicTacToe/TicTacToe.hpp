#pragma once

#include <string>

#include "Board.hpp"
#include "BoardGames/Player.hpp"

namespace TicTacToeGame {

class TicTacToe {
private:
    Board board;
    BoardGames::Player player1;
    BoardGames::Player player2;

    // boolean variable to maintain state of the game
    bool gameover = false;

    void displayInstructions() const;
    bool getPlayerNames();
    bool playTurn(const BoardGames::Player& curr_player);
    void playMultiplayer();
    void playComputer();

public:
    TicTacToe();
    void startGame();
};

}
