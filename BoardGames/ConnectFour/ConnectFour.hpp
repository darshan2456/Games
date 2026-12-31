#pragma once

#include "Player.hpp"
#include "Board.hpp"

namespace ConnectFourGame {

    class ConnectFour{
        private:
            Board board;
            Player player1;
            Player player2;
            int bestWins;
            int p1Wins;
            int p2Wins;
            static constexpr const char* HIGH_SCORE_FILE = "BoardGames/ConnectFour/highScore.txt";
            void displayScoreboard() const;
            
        public:
            ConnectFour();
            void startGame();
            void displayInstructions();
            bool getPlayerNames();
            void playMultiplayer();
            void playComputer();
    };

}
