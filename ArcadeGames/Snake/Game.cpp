#include "Game.hpp"
#include "raylib.h"
#include <cstddef>
#include "../../utils/highScore.hpp"

namespace SnakeGame {

namespace {

constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 600;
constexpr Rectangle REPLAY_BUTTON = {300, 290, 200, 50};
constexpr Rectangle EXIT_BUTTON   = {300, 360, 200, 50};

void drawButton(Rectangle bounds, const char* label, Vector2 mouse){
    bool hovered=CheckCollisionPointRec(mouse, bounds);
    Color fillColor=hovered ? Color{70, 70, 70, 255} : Color{40, 40, 40, 255};
    Color borderColor=hovered ? WHITE : LIGHTGRAY;

    DrawRectangleRec(bounds, fillColor);
    DrawRectangleLinesEx(bounds, 2.0f, borderColor);

    constexpr int fontSize=20;
    int textWidth=MeasureText(label, fontSize);
    int textX=static_cast<int>(bounds.x+(bounds.width-textWidth)/2);
    int textY=static_cast<int>(bounds.y+(bounds.height-fontSize)/2);
    DrawText(label, textX, textY, fontSize, WHITE);
}

} // namespace


Game::Game()
    : ground(40,30), snake(), gameOver(false), shouldExit(false), score(0),
      highScore(getHighScore(GAME_NAME)), lastMoveTime(0.0){
    ground.spawnFood(snake.getBody());
}

void Game::run(){
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Snake");

    SetTargetFPS(60);
    lastMoveTime=GetTime();

    while(!WindowShouldClose() && !shouldExit){
        handleInput();

        if(shouldExit){
            break;
        }

        if(!gameOver){
            update();
        }

        draw();
    }
    updateHighScore(GAME_NAME, score);
    CloseWindow();
}

void Game::handleInput(){
    if(gameOver){
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            Vector2 mouse=GetMousePosition();

            if(CheckCollisionPointRec(mouse, REPLAY_BUTTON)){
                resetGame();
            }
            else if(CheckCollisionPointRec(mouse, EXIT_BUTTON)){
                shouldExit=true;
            }
        }
        return;
    }

    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
    snake.changeDirection(Direction::UP);
    }
    else if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
        snake.changeDirection(Direction::DOWN);
    }
    else if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) {
        snake.changeDirection(Direction::LEFT);
    }
    else if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) {
        snake.changeDirection(Direction::RIGHT);
    }
}

void Game::update(){
    double currentTime=GetTime();

    if(currentTime-lastMoveTime < MOVE_INTERVAL){
        return;
    }

    lastMoveTime=currentTime;


    const Position& head=snake.getBody().front();

    //check whether snake hit a wall
    if(!ground.isInside(head)){
        gameOver=true;
        updateHighScore(GAME_NAME, score);
        return;
    }

    //check if snake ate the food
    if(head.x==ground.getFoodPosition().x && head.y==ground.getFoodPosition().y){
        score+=10;
        if(score > highScore){
            highScore = score;
        }

        //we pass true to the shouldGrow argument so snake size grows.
        snake.move(true);

        //this means no cell available to generate food
        if(!ground.spawnFood(snake.getBody())){
            gameOver=true;
        }
    }
    //moving the snake without growing the size
    else{
        snake.move();
    }


    //check for collision of snake with itself
    if(snake.checkSelfCollision()){
        gameOver=true;
    }
    if(gameOver){
        updateHighScore(GAME_NAME, score);
    }
}

//visual rendering of the ground, snake and food
void Game::draw(){
    BeginDrawing();

    ClearBackground(BLACK);

    //draw ground grid
    for(int i=0;i<ground.getColumns();i++){
        for(int j=0;j<ground.getRows();j++){
            DrawRectangleLines(i*CELL_SIZE, j*CELL_SIZE, CELL_SIZE, CELL_SIZE, DARKGRAY);
        }
    }

    //retrieve food location and colour the cell red
    Position food=ground.getFoodPosition();
    DrawRectangle(food.x * CELL_SIZE, food.y * CELL_SIZE, CELL_SIZE, CELL_SIZE, RED);

    const auto& body=snake.getBody();

    //draw the snake.
    for(std::size_t i=0;i<body.size();i++){
        DrawRectangle(body[i].x * CELL_SIZE, body[i].y * CELL_SIZE, CELL_SIZE, CELL_SIZE, i==0 ? LIME : GREEN);
    }


    if(gameOver){
        DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, Fade(BLACK, 0.55f));
    }

    DrawText(TextFormat("Score: %d", score), 10, 10, 20, WHITE);
    DrawText(TextFormat("High Score: %d", highScore), 10, 35, 20, YELLOW);

    if(gameOver){
        const char* overText="Game Over";
        int overWidth=MeasureText(overText, 40);
        DrawText(overText, (WINDOW_WIDTH-overWidth)/2, 215, 40, RED);

        Vector2 mouse=GetMousePosition();
        drawButton(REPLAY_BUTTON, "Replay", mouse);
        drawButton(EXIT_BUTTON, "Exit", mouse);
    }

    EndDrawing();
}

void Game::resetGame(){
    snake.reset();
    score=0;
    highScore=getHighScore(GAME_NAME);
    gameOver=false;
    lastMoveTime=GetTime();

    if(!ground.spawnFood(snake.getBody())){
        gameOver=true;
    }
}


}
