#include "raylib.h"
#include "enums.hpp"
#include "button.hpp"
#include <iostream>
using namespace std;

typedef struct {
    int x;
    int y;
    Dir dir;
} SnakeSeg;


typedef struct {
    int x;
    int y;
    Kind kind;
} Food;


int main() {
    const int screenWidth = 800;
    const int screenHeight = 450;
    Status status = Status::START;
    
    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(screenWidth, screenHeight, "Snake Game");
    SetTargetFPS(60);

    Button startBtn("resources/startButton.png");
    Button howToPlayBtn("resources/howToPlay.png");
    Button exitBtn("resources/exit.png");
    startBtn.init(screenWidth / 2 - 150, screenHeight / 2 - 200);
    howToPlayBtn.init(screenWidth / 2 - 150, screenHeight / 2 - 50);
    exitBtn.init(screenWidth / 2 - 150, screenHeight / 2 + 100);
    while (!WindowShouldClose()) {
        switch (status) {
        case Status::START:
            if (startBtn.handle()) status = Status::INPUT_GRID_SIZE;
            if (howToPlayBtn.handle()) status = Status::HOW_TO_PLAY;
            if (exitBtn.handle()) status = Status::QUIT;
            break;
        case Status::INPUT_GRID_SIZE:
            break;
        default:
            break;
        }

        BeginDrawing();
        ClearBackground((Color) { 255, 255, 255, 255 });
        switch (status) {
        case Status::START:
            startBtn.render();
            howToPlayBtn.render();
            exitBtn.render();
            break;
        
        default:
            break;
        }
        EndDrawing();
    }

    startBtn.unloadTex();
    howToPlayBtn.unloadTex();
    exitBtn.unloadTex();
    CloseWindow();
    return 0;
}