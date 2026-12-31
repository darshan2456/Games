#include "Tetris.hpp"
#include "Tetromino.hpp"
#include <random>
#include <raylib.h>
#include "../../utils/highScore.hpp"

namespace TetrisGame {

Tetris::Tetris()
    : ground(), rng(std::random_device{}()), currentPiece(generatePiece()), gameOver(false), score(0), highScore(getHighScore(HIGH_SCORE_FILE)), lastFallTime(0.0)
{
}

Tetromino Tetris::generatePiece(){
    std::uniform_int_distribution<int> dist(0,4);

    ShapeType type = static_cast<ShapeType>(dist(rng));

    return Tetromino(type);
}

bool Tetris::tryMove(Direction direction){
    Tetromino candidate = currentPiece;

    candidate.move(direction);

    if(!ground.isValidPosition(candidate)){
        return false;
    }

    currentPiece = candidate;

    return true;
}


bool Tetris::tryRotate(){
    Tetromino candidate = currentPiece;

    candidate.rotate();

    if(!ground.isValidPosition(candidate)){
        return false;
    }

    currentPiece=candidate;

    return true;
}

// return true when tetromino locks into the grid otherwise false
bool Tetris::update(){
    double currentTime = GetTime();

    if(currentTime - lastFallTime < FALL_INTERVAL){
        return false;
    }

    lastFallTime = currentTime;

    if(tryMove(Direction::DOWN)){
        return false;
    }

    ground.lockPiece(currentPiece);

    return true;
}


//main game loop
void Tetris::run(){
    InitWindow(
           GRID_WIDTH * CELL_SIZE,
           GRID_HEIGHT * CELL_SIZE,
           "Tetris"
       );

    SetTargetFPS(60);

    lastFallTime = GetTime();

    while(!WindowShouldClose() && !gameOver){
        if(IsKeyPressed(KEY_LEFT)){
            tryMove(Direction::LEFT);
        }
        if(IsKeyPressed(KEY_RIGHT)){
            tryMove(Direction::RIGHT);
        }
        if(IsKeyPressed(KEY_W)){
            tryRotate();
        }
        if(IsKeyPressed(KEY_A)){
            tryMove(Direction::LEFT);
        }
        if(IsKeyPressed(KEY_D)){
            tryMove(Direction::RIGHT);
        }
        //update return true means tetromino locked onto the grid
        if(update()){
            score+=ground.clearCompletedRows()*100;
            if (score > highScore) {
                highScore = score;
            }
            currentPiece = generatePiece();

            if(!ground.isValidPosition(currentPiece)){
                gameOver=true;
                break;
            }
        }

        draw();
    }
    updateHighScore(HIGH_SCORE_FILE, score);
    CloseWindow();
}

void Tetris::draw(){
    BeginDrawing();

    ClearBackground(BLACK);

    const auto& grid = ground.getGrid();

    DrawText(TextFormat("Score: %d", score), 10, 10, 20, WHITE);
    DrawText(TextFormat("High Score: %d", highScore), 10, 35, 20, YELLOW);

    //main rendering loop
    for (int row = 0; row < GRID_HEIGHT; row++) {
            for (int col = 0; col < GRID_WIDTH; col++) {

                int x = col * CELL_SIZE;
                int y = row * CELL_SIZE;

                if (grid[row][col] != 0) {
                    DrawRectangle(
                        x, y,
                        CELL_SIZE, CELL_SIZE,
                        BLUE
                    );
                }

                DrawRectangleLines(
                    x, y,
                    CELL_SIZE, CELL_SIZE,
                    DARKGRAY
                );
            }
        }

    //rendering the currently falling tetromino
    const auto positions = currentPiece.getAbsolutePositions();

    for(const Position& block:positions){
        if(block.y < 0){
            continue;
        }

        //draw the falling blocks
        DrawRectangle(block.x * CELL_SIZE, block.y * CELL_SIZE, CELL_SIZE, CELL_SIZE, YELLOW);
        //draw boundary around the falling blocks
        DrawRectangleLines(block.x * CELL_SIZE, block.y * CELL_SIZE, CELL_SIZE, CELL_SIZE, DARKGRAY);
    }

    EndDrawing();
}


}
