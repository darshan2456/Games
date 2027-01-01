#pragma once

#include <string>

#include "Player.hpp"
#include "Board.hpp"

namespace TicTacToeGame {

    class TicTacToe{
        private:
            Board board;
            Player player1;
            Player player2;
            int bestWins;
            int p1Wins;
            int p2Wins;
            static constexpr const char* GAME_NAME = "tictactoe";

            void displayScoreboard(const std::string& winnerName, bool isNewRecord) const;

            //boolean variable to maintain state of the game
            bool gameover;

            void  displayInstructions() const;
            bool getPlayerNames();
            bool playTurn(const Player& curr_player);
            void playMultiplayer();
            void playComputer();

        public:
            TicTacToe();
            void startGame();
    };

}
