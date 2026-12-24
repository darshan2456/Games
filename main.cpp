#include <iostream>

#include "BoardGames/TicTacToe/TicTacToe.hpp"
#include "BoardGames/ConnectFour/ConnectFour.hpp"
#include "ArcadeGames/Snake/Game.hpp"
#include "ArcadeGames/Tetris/Tetris.hpp"
#include "utils/safeInput.hpp"

using namespace ConnectFourGame;
using namespace TicTacToeGame;
using namespace SnakeGame;
using namespace TetrisGame;

int main() {

    while (1) {

        int game_choice;

        int game_status = safeInputInt(
            game_choice,
            "Welcome to Games by Darshan Mukul Parekh\n"
            "Type 'help' at any terminal prompt for rules and controls.\n\n"
            "Press '1' to play Tic Tac Toe\n"
            "Press '2' to play Connect Four\n"
            "Press 3 to play Snake\n"
            "Press 4 to play Tetris\n"
            "Press '-1' to exit\n"
            "Enter here:- ",
            1,
            4
        );

        if (game_status == INPUT_EXIT_SIGNAL ||
            game_status == INPUT_EOF_SIGNAL) {
            return 0;
        }

        if (game_status == 0) {
            continue;
        }

        switch (game_choice) {

            case 1: {
                TicTacToeGame::TicTacToe game;
                game.startGame();
                break;
            }

            case 2: {
                ConnectFourGame::ConnectFour game;
                game.startGame();
                break;
            }

            case 3: {
                Game game;
                game.run();
                break;
            }

            case 4: {
                Tetris game;
                game.run();
                break;
            }

            default:
                std::cout<<"\nInvalid choice lol. Try again\n\n";
        }
     }

}
