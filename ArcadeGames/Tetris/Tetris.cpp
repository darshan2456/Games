#include "Tetris.hpp"
#include "../../utils/direction.hpp"
#include "../../utils/vec2.hpp"
#include "Ground.hpp"
#include "Tetromino.hpp"
#include "Types.hpp"
#include <random>
#include <raylib.h>

namespace TetrisGame {

Tetris::Tetris()
    : rng(std::random_device { }())
    , currentPiece(generatePiece())
{
}

Tetromino Tetris::generatePiece()
{
    std::uniform_int_distribution<int> dist(0, 4);

    const auto type = static_cast<ShapeType>(dist(rng));

    return Tetromino(type);
}

bool Tetris::tryMove(utils::Direction direction)
{
    Tetromino candidate = currentPiece;

    candidate.move(direction);

    if (!ground.isValidPosition(candidate)) {
        return false;
    }

    currentPiece = candidate;

    return true;
}

bool Tetris::tryRotate()
{
    Tetromino candidate = currentPiece;

    candidate.rotate();

    if (!ground.isValidPosition(candidate)) {
        return false;
    }

    currentPiece = candidate;

    return true;
}

// return true when tetromino locks into the grid otherwise false
bool Tetris::update()
{
    const double currentTime = GetTime();

    if (currentTime - lastFallTime < FALL_INTERVAL) {
        return false;
    }

    lastFallTime = currentTime;

    if (tryMove(utils::Direction::DOWN)) {
        return false;
    }

    ground.lockPiece(currentPiece);

    return true;
}

// main game loop
void Tetris::run()
{
    InitWindow(GRID_BOUNDS.width() * CELL_SIZE, GRID_BOUNDS.height() * CELL_SIZE, "Tetris");

    // NOLINTNEXTLINE(*-magic-numbers)
    SetTargetFPS(60);

    lastFallTime = GetTime();

    while (!WindowShouldClose() && !gameOver) {
        if (IsKeyPressed(KEY_LEFT)) {
            tryMove(utils::Direction::LEFT);
        }
        if (IsKeyPressed(KEY_RIGHT)) {
            tryMove(utils::Direction::RIGHT);
        }
        if (IsKeyPressed(KEY_W)) {
            tryRotate();
        }
        if (IsKeyPressed(KEY_A)) {
            tryMove(utils::Direction::LEFT);
        }
        if (IsKeyPressed(KEY_D)) {
            tryMove(utils::Direction::RIGHT);
        }
        // update return true means tetromino locked onto the grid
        if (update()) {
            score += ground.clearCompletedRows() * POINTS_PER_ROW;

            currentPiece = generatePiece();

            if (!ground.isValidPosition(currentPiece)) {
                gameOver = true;
                break;
            }
        }

        draw();
    }

    CloseWindow();
}

void Tetris::draw()
{
    BeginDrawing();

    ClearBackground(BLACK);

    const auto& grid = ground.getGrid();

    // NOLINTNEXTLINE(*-magic-numbers,*-vararg)
    DrawText(TextFormat("Score: %d", score), 10, 10, 20, WHITE);

    // main rendering loop
    for (int row = 0; row < GRID_BOUNDS.height(); row++) {
        for (int col = 0; col < GRID_BOUNDS.width(); col++) {

            const int x = col * CELL_SIZE;
            const int y = row * CELL_SIZE;

            if (grid[row][col] != 0) {
                DrawRectangle(x, y, CELL_SIZE, CELL_SIZE, BLUE);
            }

            DrawRectangleLines(x, y, CELL_SIZE, CELL_SIZE, DARKGRAY);
        }
    }

    // rendering the currently falling tetromino
    const auto positions = currentPiece.getAbsolutePositions();

    for (const utils::Vec2& block : positions) {
        if (block.y < 0) {
            continue;
        }

        // draw the falling blocks
        DrawRectangle(block.x * CELL_SIZE, block.y * CELL_SIZE, CELL_SIZE, CELL_SIZE, YELLOW);
        // draw boundary around the falling blocks
        DrawRectangleLines(
            block.x * CELL_SIZE, block.y * CELL_SIZE, CELL_SIZE, CELL_SIZE, DARKGRAY);
    }

    EndDrawing();
}

}
