#include "readPromptLine.hpp"
#include "safeInput.hpp"

#include <iostream>

namespace {
void showHelp()
{
    const std::string menu =
        "\n=== Games Help Manual ===\n"
        "1. Tic Tac Toe\n"
        "2. Connect Four\n"
        "3. Snake\n"
        "4. Tetris\n"
        "5. Navigation\n"
        "Choose a topic or enter -1 to resume: ";

    while (true) {
        int topic;
        int status = safeInputInt(topic, menu, 1, 5);
        if (status == INPUT_EXIT_SIGNAL || status == INPUT_EOF_SIGNAL) {
            return;
        }
        if (status == 0) {
            continue;
        }

        switch (topic) {
            case 1:
                std::cout << "\nTic Tac Toe\n"
                             "Choose an empty square by number. The center is 5.\n"
                             "  1 2 3\n  4 5 6\n  7 8 9\n"
                             "Line up three marks in a row, column or diagonal to win.\n";
                break;
            case 2:
                std::cout << "\nConnect Four\n"
                             "Pick a column from 0 (left) to 6 (right). Your piece falls\n"
                             "to the lowest empty space. Connect four horizontally,\n"
                             "vertically or diagonally to win.\n";
                break;
            case 3:
                std::cout << "\nSnake\n"
                             "Steer with the arrow keys or W, A, S and D.\n"
                             "Eat red food to grow. Avoid the walls and your tail.\n";
                break;
            case 4:
                std::cout << "\nTetris\n"
                             "Move with Left/Right or A/D. Press W to rotate.\n"
                             "Fill a row to clear it. Keep the stack below the top.\n";
                break;
            case 5:
                std::cout << "\nNavigation\n"
                             "Type help at any terminal prompt. Enter -1 here to resume.\n"
                             "Outside help, enter -1 at number prompts or X at name prompts to exit.\n"
                             "Choose 2 for two players in board games. Computer mode is coming soon.\n"
                             "Close the Snake or Tetris window to return to the launcher.\n";
                break;
        }
    }
}
}

bool readPromptLine(std::string& line, const std::string& prompt)
{
    // The manual uses safeInputInt too. Keep only one menu open.
    static bool inHelp = false;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            return false;
        }
        if (line != "help") {
            return true;
        }
        if (inHelp) {
            std::cout << "\nYou are already in the Help Manual.\n";
            continue;
        }
        inHelp = true;
        showHelp();
        inHelp = false;
        if (!std::cin) {
            return false;
        }
    }
}
