#include <iostream>
#include <string>
#include "ConnectFour.hpp"
#include "Player.hpp"
#include "../../utils/clearScreen.hpp"
#include "../../utils/safeInput.hpp"
#include "../../utils/highScore.hpp"

namespace ConnectFourGame {

ConnectFour::ConnectFour()
    : player1("Player1", 'R'), player2("Player2", 'Y'),
      bestWins(getHighScore(GAME_NAME)), p1Wins(0), p2Wins(0) {
}

void ConnectFour::displayScoreboard(const std::string& winnerName, bool isNewRecord) const {
    int diff = (p1Wins > p2Wins) ? (p1Wins - p2Wins) : (p2Wins - p1Wins);

    std::cout << "\n" << winnerName << " won!\n";
    if (isNewRecord) {
        std::cout << "New All-Time Session Wins Record: " << bestWins << "!\n";
    }

    std::cout << "[Scoreboard] "
              << player1.getName() << ": " << p1Wins << " | "
              << player2.getName() << ": " << p2Wins << " | ";

    if (p1Wins > p2Wins) {
        std::cout << "Lead: " << player1.getName() << " (+" << diff << ")";
    } else if (p2Wins > p1Wins) {
        std::cout << "Lead: " << player2.getName() << " (+" << diff << ")";
    } else {
        std::cout << "Tied (Diff: 0)";
    }

    std::cout << " | All-Time Record: " << bestWins << "\n\n";
}

void ConnectFour::displayInstructions() {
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

bool ConnectFour::getPlayerNames() {
    std::string name1;
    std::string name2;

    while (true) {

        while (true) {
            int status = safeInputString(
                name1,
                "Enter name of first player: ",
                20
            );

            if (status == 0) {
                continue;
            }

            if (status == INPUT_EXIT_SIGNAL ||
                status == INPUT_EOF_SIGNAL) {
                return false;
            }

            break;
        }

        while (true) {
            int status = safeInputString(
                name2,
                "Enter name of second player: ",
                20
            );

            if (status == 0) {
                continue;
            }

            if (status == INPUT_EXIT_SIGNAL ||
                status == INPUT_EOF_SIGNAL) {
                return false;
            }

            break;
        }

        if (name1 == name2) {
            std::cout << "Names cannot be identical. Try again.\n\n";
            continue;
        }

        player1 = Player(name1, 'R');
        player2 = Player(name2, 'Y');

        return true;
    }
}

void ConnectFour::playMultiplayer(){
    bestWins = getHighScore(GAME_NAME);
    p1Wins = 0;
    p2Wins = 0;
    while(1){
        board.reset();

        displayInstructions();

        if(!getPlayerNames()){
            return;
        }
        clearScreen();
        board.display();

        bool player1Turn=true;
        bool gameover=false;

        //main game loop
        while(!gameover && !board.isFull()){
            const Player& currentplayer=player1Turn? player1 : player2;

            int col;

            std::cout<<"\n"<<currentplayer.getName()<<"'s turn"<<"\n\n";

            int status=safeInputInt(col,  "\nEnter column (0-6): ", 0, 6);

            if (status == INPUT_EXIT_SIGNAL || status == INPUT_EOF_SIGNAL) {
                std::cout << "\nExiting Connect Four...\n";
                return;
            }

            if (status == 0) {
                std::cout << "Invalid input. Try again.\n";
                continue;
            }

            if(!board.dropDisk(col, currentplayer.getSymbol())){
                std::cout<< "\nColumn is full. Choose another column\n\n";
                continue;
            }
            char winner = board.checkWin();

            clearScreen();
            board.display(board.getWinningCells());

            if(winner!=' '){
                int winnerWins = player1Turn ? ++p1Wins : ++p2Wins;
                bool isNewRecord = updateHighScore(GAME_NAME, winnerWins);
                if(isNewRecord){
                    bestWins = winnerWins;
                }
                displayScoreboard(currentplayer.getName(), isNewRecord);
                gameover=true;
                break;
            }

            //switch turns with a boolean variable toggle
            player1Turn = !player1Turn;
        }

        if(!gameover){
            std::cout<< "\nGame Draw!\n";
        }

        std::cout << "\n----------------------------------\n";

    }
}

void ConnectFour::playComputer() {
    std::cout << "\nComputer mode coming soon...\n\n";
}



void ConnectFour::startGame() {

    while (true) {

        int mode;

        int status = safeInputInt(
            mode,
            "\nEnter 1 for computer and 2 for multiplayer: ",
            1,
            2
        );

        if (status == 0) {
            continue;
        }

        if (status == INPUT_EXIT_SIGNAL ||
            status == INPUT_EOF_SIGNAL) {
            std::cout << "\nExiting Connect Four...\n";
            return;
        }

        if (mode == 1) {
            playComputer();
        }
        else {
            playMultiplayer();
        }
    }
}

}
