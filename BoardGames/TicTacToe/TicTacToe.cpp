#include "TicTacToe.hpp"
#include "../../utils/clearScreen.hpp"
#include "../../utils/safeInput.hpp"
#include "../Player.hpp"
#include <iostream>
#include <string>
#include <string_view>

namespace TicTacToeGame {

namespace {

    // Asks until the name is valid. Lets InputAborted through.
    std::string readPlayerName(std::string_view prompt)
    {
        while (true) {
            try {
                return safeInputString(prompt, BoardGames::Player::MAX_NAME_LENGTH);
            } catch (const InvalidInput& e) {
                std::cout << "\n" << e.what() << "\n";
            }
        }
    }

}

TicTacToe::TicTacToe()
    : player1("Player1", 'X')
    , player2("Player2", 'O')
{
}

// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
void TicTacToe::displayInstructions() const
{
    std::cout << "\n===================================\n\n";
    std::cout << "Welcome to tic tac toe multiplayer\n\n";

    std::cout << "These are the positions corresponding to the given numbers:-\n";

    std::cout << "-------------\n";
    std::cout << "| 1 | 2 | 3 |\n";
    std::cout << "-------------\n";
    std::cout << "| 4 | 5 | 6 |\n";
    std::cout << "-------------\n";
    std::cout << "| 7 | 8 | 9 |\n";
    std::cout << "-------------\n";

    std::cout << "Rules are the same as normal. Enjoy the game!!!\n\n";
}

bool TicTacToe::getPlayerNames()
{
    try {
        while (true) {
            const std::string name1
                = readPlayerName("Enter name of first player (20 chars max, enter 'X' to exit):- ");
            const std::string name2 = readPlayerName(
                "Enter name of second player (20 chars max, enter 'X' to exit):- ");

            if (name1 == name2) {
                std::cout << "Both player names cannot be same. Try again.\n\n";
                continue;
            }

            player1 = BoardGames::Player(name1, 'X');
            player2 = BoardGames::Player(name2, 'O');

            return true;
        }
    } catch (const InputAborted&) {
        std::cout << "\nExiting tic tac toe multiplayer....\n\n";
        return false;
    }
}

bool TicTacToe::playTurn(const BoardGames::Player& curr_player)
{
    while (true) {
        int choice = 0;

        std::cout << curr_player.getName() << "'s turn:- ";

        try {
            // NOLINTNEXTLINE(*-magic-numbers)
            choice = safeInputInt("\nEnter here:- ", 1, 9);
        } catch (const InvalidInput& e) {
            std::cout << "\n" << e.what() << "\n\n";
            std::cout << "Invalid input. Try again\n";
            continue;
        } catch (const InputAborted&) {
            std::cout << "\nExiting tic tac toe multiplayer....\n\n";
            return false;
        }

        // convert choice into rows and columns
        const int row = (choice - 1) / 3;
        const int col = (choice - 1) % 3;

        if (!board.makeMove({ col, row }, curr_player.getSymbol())) {
            std::cout << "Position already filled. Try again.\n\n";
            continue;
        }

        clearScreen();
        board.display();

        return true;
    }
}

// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
void TicTacToe::playComputer() { std::cout << "\nComing soon.....\n\n"; }

void TicTacToe::playMultiplayer()
{
    while (true) {
        board.reset();
        gameover = false;

        displayInstructions();

        if (!getPlayerNames()) {
            return;
        }

        clearScreen();
        board.display();

        // true=player1's turn
        // false=player2's turn
        bool player1Turn = true;

        // game loop
        while (!gameover && !board.isFull()) {
            const BoardGames::Player& currentPlayer = player1Turn ? player1 : player2;

            if (!playTurn(currentPlayer)) {
                return;
            }

            // check whether current player won
            if (board.checkWinner(currentPlayer.getSymbol())) {
                std::cout << "\n" << currentPlayer.getName() << " won!!!\n";
                gameover = true;
                break;
            }

            // toggle variable to pass turns between each player
            player1Turn = !player1Turn;
        }

        if (!gameover) {
            std::cout << "\nGame Draw\n";
        }

        std::cout << "----------------------------------";
    }
}

// main TicTacToe launcher
void TicTacToe::startGame()
{
    while (true) {
        int mode = 0;

        try {
            mode = safeInputInt("\nEnter 1 for computer and 2 for multiplayer:- ", 1, 2);
        } catch (const InvalidInput& e) {
            std::cout << "\n" << e.what() << "\n\n";
            continue;
        } catch (const InputAborted&) {
            std::cout << "\nExiting tic tac toe.....\n\n";
            return;
        }

        if (mode == 1) {
            playComputer();
        } else if (mode == 2) {
            playMultiplayer();
        }
    }
}

}
