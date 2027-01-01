#include "menu.hpp"
#include "raylib.h"
#include <vector>

namespace {
struct MenuButton {
  Rectangle bounds;
  const char *title;
  const char *subtitle;
  MenuChoice choice;
};

void drawButton(const MenuButton &btn, bool hovered, Color accent) {
  Color bg = hovered ? accent : Color{42, 46, 56, 255};
  Color border = hovered ? RAYWHITE : accent;

  DrawRectangleRec(btn.bounds, bg);
  DrawRectangleLinesEx(btn.bounds, 2.0f, border);

  int titleWidth = MeasureText(btn.title, 22);
  int titleX = (int)(btn.bounds.x + (btn.bounds.width - titleWidth) / 2);
  int titleY = (int)(btn.bounds.y + 14);
  DrawText(btn.title, titleX, titleY, 22, RAYWHITE);

  int subWidth = MeasureText(btn.subtitle, 14);
  int subX = (int)(btn.bounds.x + (btn.bounds.width - subWidth) / 2);
  int subY = (int)(btn.bounds.y + 42);
  DrawText(btn.subtitle, subX, subY, 14, LIGHTGRAY);
}
} // namespace

MenuChoice showMainMenu() {
  const int screenWidth = 800;
  const int screenHeight = 560;

  InitWindow(screenWidth, screenHeight, "Games - Main Menu");
  SetTargetFPS(60);

  const std::vector<MenuButton> buttons = {
      {{90, 190, 280, 72},
       "1. Tic Tac Toe",
       "Opens in Terminal",
       MenuChoice::TicTacToe},
      {{90, 285, 280, 72},
       "2. Connect Four",
       "Opens in Terminal",
       MenuChoice::ConnectFour},
      {{430, 190, 280, 72},
       "3. Snake",
       "Opens Raylib Window",
       MenuChoice::Snake},
      {{430, 285, 280, 72},
       "4. Tetris",
       "Opens Raylib Window",
       MenuChoice::Tetris},
      {{280, 415, 240, 60}, "Exit", "Close Application", MenuChoice::Exit}};

  MenuChoice selected = MenuChoice::Exit;

  while (!WindowShouldClose()) {
    Vector2 mouse = GetMousePosition();
    bool chosen = false;

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
      for (const auto &btn : buttons) {
        if (CheckCollisionPointRec(mouse, btn.bounds)) {
          selected = btn.choice;
          chosen = true;
          break;
        }
      }
    }

    if (IsKeyPressed(KEY_ONE)) {
      selected = MenuChoice::TicTacToe;
      chosen = true;
    }
    if (IsKeyPressed(KEY_TWO)) {
      selected = MenuChoice::ConnectFour;
      chosen = true;
    }
    if (IsKeyPressed(KEY_THREE)) {
      selected = MenuChoice::Snake;
      chosen = true;
    }
    if (IsKeyPressed(KEY_FOUR)) {
      selected = MenuChoice::Tetris;
      chosen = true;
    }

    if (chosen) {
      break;
    }

    BeginDrawing();
    ClearBackground(Color{24, 26, 32, 255});

    const char *heading = "GAMES COLLECTION";
    int headingWidth = MeasureText(heading, 38);
    DrawText(heading, (screenWidth - headingWidth) / 2, 48, 38, RAYWHITE);
    DrawText("TERMINAL GAMES", 125, 150, 20, SKYBLUE);
    DrawText("RAYLIB GUI GAMES", 455, 150, 20, GREEN);

    for (const auto &btn : buttons) {
      bool hovered = CheckCollisionPointRec(mouse, btn.bounds);
      Color accent = (btn.choice == MenuChoice::Exit) ? MAROON
                     : (btn.choice == MenuChoice::TicTacToe ||
                        btn.choice == MenuChoice::ConnectFour)
                         ? Color{52, 110, 175, 255}
                         : Color{46, 139, 87, 255};

      drawButton(btn, hovered, accent);
    }

    const char *hint = "Click a button or press 1-4 | ESC to exit";
    int hintWidth = MeasureText(hint, 16);
    DrawText(hint, (screenWidth - hintWidth) / 2, 510, 16, GRAY);

    EndDrawing();
  }

  CloseWindow();
  return selected;
}