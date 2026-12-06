#include "raylib.h"
#include "enums.hpp"
#include "button.hpp"
#include "textBox.hpp"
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
    const int pixelSize = 25;
    const int minRow = 5, maxRow = 18, minCol = 5, maxCol = 32;
    int mapRow, mapCol;
    Status status = Status::START;
    Button startBtn("resources/startButton.png");
    Button howToPlayBtn("resources/howToPlay.png");
    Button exitBtn("resources/exit.png");
    Button doneBtn("resources/done.png");
    textBox rowBox(375, 140, 2, true);
    textBox colBox(350, 85, 2, true);
    
    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(screenWidth, screenHeight, "Snake Game");
    SetTargetFPS(60);
    
    startBtn.init(screenWidth / 2 - 150, screenHeight / 2 - 200);
    howToPlayBtn.init(screenWidth / 2 - 150, screenHeight / 2 - 50);
    exitBtn.init(screenWidth / 2 - 150, screenHeight / 2 + 100);
    doneBtn.init(screenWidth - 350, screenHeight - 150);
    
    while (!WindowShouldClose() && status != Status::QUIT) {
        switch (status) {
        case Status::START:
            if (startBtn.handle()) status = Status::INPUT_GRID_SIZE;
            if (howToPlayBtn.handle()) status = Status::HOW_TO_PLAY;
            if (exitBtn.handle()) status = Status::QUIT;
            break;
        case Status::INPUT_GRID_SIZE:
            rowBox.handle();
            colBox.handle();
            if (doneBtn.handle()) {
                string rowStr = rowBox.getVal(), colStr = colBox.getVal();
                if (rowStr == "") mapRow = minRow;
                else mapRow = max(minRow, min(maxRow, stoi(rowStr)));
                if (colStr == "") mapCol = minCol;
                else mapCol = max(minCol, min(maxCol, stoi(colStr)));
                cout << "DEBUG: row = " << mapRow << ", col = " << mapCol << "\n";
                status = Status::RUNNING;
            }
            break;
        default:
            break;
        }

        BeginDrawing();
        ClearBackground(WHITE);
        switch (status) {
        case Status::START:
            startBtn.render();
            howToPlayBtn.render();
            exitBtn.render();
            break;
        case Status::INPUT_GRID_SIZE:
            DrawText("Input map width: ", 100, 100, 30, BLACK);
            DrawText("Input map height: ", 100, 150, 30, BLACK);
            DrawText("row: 5 ~ 18, col: 5 ~ 32", 100, 200, 30, BLACK);
            DrawText("automatically constrained on clicking Done", 100, 250, 20, BLACK);
            rowBox.render();
            colBox.render();
            doneBtn.render();
        default:
            break;
        }
        EndDrawing();
    }

    startBtn.unloadTex();
    howToPlayBtn.unloadTex();
    exitBtn.unloadTex();
    doneBtn.unloadTex();
    CloseWindow();
    return 0;
}