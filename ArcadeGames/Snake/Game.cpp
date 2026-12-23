#include "Game.hpp"
#include "../../utils/vec2.hpp"
#include "raylib.h"
#include <cstddef>

namespace SnakeGame {

Game::Game()
    : ground(BOUNDS)
{
    ground.spawnFood(snake.getBody());
}

void Game::run()
{
    InitWindow(BOUNDS.width() * CELL_SIZE, BOUNDS.height() * CELL_SIZE, "Snake");

    // NOLINTNEXTLINE(*-magic-numbers)
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        handleInput();

        if (!gameOver) {
            update();
        }

        draw();
    }

    CloseWindow();
}

void Game::handleInput()
{
    if (gameOver) {
        return;
    }

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
        snake.changeDirection(utils::Direction::UP);
    } else if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        snake.changeDirection(utils::Direction::DOWN);
    } else if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) {
        snake.changeDirection(utils::Direction::LEFT);
    } else if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
        snake.changeDirection(utils::Direction::RIGHT);
    }
}

void Game::update()
{
    const double currentTime = GetTime();

    if (currentTime - lastMoveTime < MOVE_INTERVAL) {
        return;
    }

    lastMoveTime = currentTime;

    const utils::Vec2& head = snake.getBody().front();

    // check whether snake hit a wall
    if (!ground.getBounds().contains(head)) {
        gameOver = true;
        return;
    }

    // check if snake ate the food
    if (head == ground.getFoodPosition()) {
        score += POINTS_PER_FOOD;

        // we pass true to the shouldGrow argument so snake size grows.
        snake.move(true);

        // this means no cell available to generate food
        if (!ground.spawnFood(snake.getBody())) {
            gameOver = true;
        }
    }
    // moving the snake without growing the size
    else {
        snake.move();
    }

    // check for collision of snake with itself
    if (snake.checkSelfCollision()) {
        gameOver = true;
    }
}

// visual rendering of the ground, snake and food
void Game::draw()
{
    BeginDrawing();

    ClearBackground(BLACK);

    // draw ground grid
    for (int i = 0; i < BOUNDS.width(); i++) {
        for (int j = 0; j < BOUNDS.height(); j++) {
            DrawRectangleLines(i * CELL_SIZE, j * CELL_SIZE, CELL_SIZE, CELL_SIZE, DARKGRAY);
        }
    }

    // retrieve food location and colour the cell red
    const utils::Vec2 food = ground.getFoodPosition();
    DrawRectangle(food.x * CELL_SIZE, food.y * CELL_SIZE, CELL_SIZE, CELL_SIZE, RED);

    const auto& body = snake.getBody();

    // draw the snake.
    for (std::size_t i = 0; i < body.size(); i++) {
        DrawRectangle(body[i].x * CELL_SIZE, body[i].y * CELL_SIZE, CELL_SIZE, CELL_SIZE,
            i == 0 ? LIME : GREEN);
    }

    // NOLINTNEXTLINE(*-magic-numbers,*-vararg)
    DrawText(TextFormat("Score: %d", score), 10, 10, 20, WHITE);

    if (gameOver) {
        // NOLINTNEXTLINE(*-magic-numbers)
        DrawText("Game Over", 330, 280, 30, RED);
    }

    EndDrawing();
}

}
