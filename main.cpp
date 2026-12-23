#include <iostream>

#include "ArcadeGames/Snake/Game.hpp"
#include "ArcadeGames/Tetris/Tetris.hpp"
#include "BoardGames/ConnectFour/ConnectFour.hpp"
#include "BoardGames/TicTacToe/TicTacToe.hpp"
#include "utils/safeInput.hpp"

using namespace ConnectFourGame;
using namespace TicTacToeGame;
using namespace SnakeGame;
using namespace TetrisGame;

int main()
{

    while (true) {

        int game_choice = 0;

        try {
            game_choice
                = safeInputInt("Welcome to Games by Darshan Mukul Parekh\n"
                               "(At any point, press '-1' to exit that particular stage)\n\n"
                               "Press '1' to play Tic Tac Toe\n"
                               "Press '2' to play Connect Four\n"
                               "Press 3 to play Snake\n"
                               "Press 4 to play Tetris\n"
                               "Press '-1' to exit\n"
                               "Enter here:- ",
                    1, 4);
        } catch (const InvalidInput& e) {
            std::cout << "\n" << e.what() << "\n\n";
            continue;
        } catch (const InputAborted&) {
            return 0;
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
            std::cout << "\nInvalid choice lol. Try again\n\n";
        }
    }
}
