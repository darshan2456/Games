#include <raylib.h>

void Tetris(){
    InitWindow(400, 500, "Tetris game");

    while(!WindowShouldClose()){
        BeginDrawing();

        DrawText("COMING SOON......", 70, 100, 35, RED);

        EndDrawing();
    }

    CloseWindow();
}
