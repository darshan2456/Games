#include "ConnectFour.hpp"
#include "../../utils/clearScreen.hpp"
#include "../../utils/safeInput.hpp"
#include "../Player.hpp"
#include <iostream>
#include <string>
#include <string_view>

namespace ConnectFourGame {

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

ConnectFour::ConnectFour()
    : player1("Player1", 'R')
    , player2("Player2", 'Y')
{
}

// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
void ConnectFour::displayInstructions()
{
    std::cout << "\n===================================\n\n";
    std::cout << "Welcome to Connect Four Multiplayer!\n\n";

    std::cout << "Players take turns dropping discs into columns.\n";
    std::cout << "Connect four consecutive discs horizontally,\n";
    std::cout << "vertically or diagonally to win!\n\n";

    std::cout << "Column positions:\n\n";
    std::cout << "0   1   2   3   4   5   6\n\n";

    std::cout << "Player 1: R (Red)\n";
    std::cout << "Player 2: Y (Yellow)\n\n";

    std::cout << "Enter -1 anytime to exit.\n\n";
}

bool ConnectFour::getPlayerNames()
{
    try {
        while (true) {
            const std::string name1 = readPlayerName("Enter name of first player: ");
            const std::string name2 = readPlayerName("Enter name of second player: ");

            if (name1 == name2) {
                std::cout << "Names cannot be identical. Try again.\n\n";
                continue;
            }

            player1 = BoardGames::Player(name1, 'R');
            player2 = BoardGames::Player(name2, 'Y');

            return true;
        }
    } catch (const InputAborted&) {
        return false;
    }
}

void ConnectFour::playMultiplayer()
{
    while (true) {
        board.reset();

        displayInstructions();

        if (!getPlayerNames()) {
            return;
        }

        clearScreen();
        board.display();

        bool player1Turn = true;
        bool gameover = false;

        // main game loop
        while (!gameover && !board.isFull()) {
            const BoardGames::Player& currentplayer = player1Turn ? player1 : player2;

            int col = 0;

            std::cout << "\n" << currentplayer.getName() << "'s turn" << "\n\n";

            try {
                col = safeInputInt("\nEnter column (0-6): ", 0, Board::BOUNDS.width() - 1);
            } catch (const InvalidInput& e) {
                std::cout << "\n" << e.what() << "\n\n";
                std::cout << "Invalid input. Try again.\n";
                continue;
            } catch (const InputAborted&) {
                std::cout << "\nExiting Connect Four...\n";
                return;
            }

            if (!board.dropDisk(col, currentplayer.getSymbol())) {
                std::cout << "\nColumn is full. Choose another column\n\n";
                continue;
            }

            clearScreen();
            board.display();

            const char winner = board.checkWin();

            if (winner != ' ') {
                std::cout << "\n" << currentplayer.getName() << " won";
                gameover = true;
                break;
            }

            // switch turns with a boolean variable toggle
            player1Turn = !player1Turn;
        }

        if (!gameover) {
            std::cout << "\nGame Draw!\n";
        }

        std::cout << "\n----------------------------------\n";
    }
}

// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
void ConnectFour::playComputer() { std::cout << "\nComputer mode coming soon...\n\n"; }

void ConnectFour::startGame()
{

    while (true) {

        int mode = 0;

        try {
            mode = safeInputInt("\nEnter 1 for computer and 2 for multiplayer: ", 1, 2);
        } catch (const InvalidInput& e) {
            std::cout << "\n" << e.what() << "\n\n";
            continue;
        } catch (const InputAborted&) {
            std::cout << "\nExiting Connect Four...\n";
            return;
        }

        if (mode == 1) {
            playComputer();
        } else {
            playMultiplayer();
        }
    }
}

}
