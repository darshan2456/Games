#include <iostream>

#include "ArcadeGames/Snake/Game.hpp"
#include "ArcadeGames/Tetris/Tetris.hpp"
#include "BoardGames/ConnectFour/ConnectFour.hpp"
#include "BoardGames/TicTacToe/TicTacToe.hpp"
#include "utils/clearScreen.hpp"
#include "utils/menu.hpp"
#include "utils/safeInput.hpp"

using namespace ConnectFourGame;
using namespace TicTacToeGame;
using namespace SnakeGame;
using namespace TetrisGame;

void runTerminalMenu() {
  while (1) {

    int game_choice;

    int game_status = safeInputInt(
        game_choice,
        "\nWelcome to Games by Darshan Mukul Parekh\n"
        "(At any point, press '-1' to exit that particular stage)\n"
        "Press '1' to play Tic Tac Toe\n"
        "Press '2' to play Connect Four\n"
        "Press 3 to play Snake\n"
        "Press 4 to play Tetris\n"
        "Press '-1' to exit\n"
        "Enter here:- ",
        1, 4);

    if (game_status == INPUT_EXIT_SIGNAL || game_status == INPUT_EOF_SIGNAL) {
      return;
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
      std::cout << "\nInvalid choice lol. Try again\n\n";
    }
  }
}

void runGuiMenu() {
  while (true) {
    MenuChoice choice = showMainMenu();
    clearScreen();

    switch (choice) {
    case MenuChoice::Exit:
      return;

    case MenuChoice::TicTacToe: {
      TicTacToeGame::TicTacToe game;
      game.startGame();
      break;
    }

    case MenuChoice::ConnectFour: {
      ConnectFourGame::ConnectFour game;
      game.startGame();
      break;
    }

    case MenuChoice::Snake: {
      Game game;
      game.run();
      break;
    }

    case MenuChoice::Tetris: {
      Tetris game;
      game.run();
      break;
    }
    }
  }
}

int main() {
  int ui_choice = 0;

  while (1) {
    int ui_status = safeInputInt(
        ui_choice,
        "Welcome to Games by Darshan Mukul Parekh\n"
        "(At any point, press '-1' to exit that particular stage)\n\n"
        "Press '1' to use the Terminal Menu\n"
        "Press '2' to use the Raylib GUI Menu\n"
        "Press '-1' to exit\n"
        "Enter here:- ",
        1, 2);

    if (ui_status == INPUT_EXIT_SIGNAL || ui_status == INPUT_EOF_SIGNAL) {
      return 0;
    }

    if (ui_status == 0) {
      continue;
    }

    break;
  }
  clearScreen();
  if (ui_choice == 1) {
    runTerminalMenu();
  } else if (ui_choice == 2) {
    runGuiMenu();
  }
}
