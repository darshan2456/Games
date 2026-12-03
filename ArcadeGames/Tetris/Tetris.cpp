#include "Tetris.hpp"
#include "Types.hpp"
#include <random>
#include <raylib.h>

Tetris::Tetris()
    : ground(), rng(std::random_device{}()), currentPiece(generatePiece()), gameOver(false), score(0), lastFallTime(0.0)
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

        //update return true means tetromino locked onto the grid
        if(update()){
            score+=clearCompletedRows()*100;

            currentPiece = generatePiece();

            if(!ground.isValidPosition(currentPiece)){
                gameOver=true;
                break;
            }
        }

        BeginDrawing();

        ClearBackground(BLACK);

        draw();

        EndDrawing();
    }

    CloseWindow();
}
