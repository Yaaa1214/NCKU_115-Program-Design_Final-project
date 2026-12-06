#include "raylib.h"
#include "enums.hpp"
#include "button.hpp"
#include "textBox.hpp"
#include <iostream>
using namespace std;

typedef struct {
    int x;
    int y;
} SnakeSeg;


typedef struct {
    int x;
    int y;
    Kind kind;
} Food;

void drawMap(int mapRow, int mapCol, int pixelSize, int screenWidth, int screenHeight) {
    float startX = screenWidth / 2 - pixelSize * mapCol / 2.0;
    float startY = screenHeight / 2 - pixelSize * mapRow / 2.0;
    for (int i = 0 ; i <= mapRow ; i ++) {
        DrawLine(
            startX,
            startY + i * pixelSize,
            startX + pixelSize * mapCol,
            startY + i * pixelSize,
            LIGHTGRAY
        );
    }
    for (int i = 0; i <= mapCol; i++) {
        DrawLine(
            startX + i * pixelSize,
            startY,
            startX + i * pixelSize,
            startY + pixelSize * mapRow,
            LIGHTGRAY
        );
    }
}

// directionTo() and GetBodyTexture() are written by Claude 5.5 Sonnet and have been reviewed
Dir DirectionTo(const SnakeSeg &center, const SnakeSeg &other) {
    if (other.x < center.x) return Dir::UP;
    if (other.x > center.x) return Dir::DOWN;
    if (other.y < center.y) return Dir::LEFT;
    return Dir::RIGHT;
}

int GetBodyTexture(const SnakeSeg &prev, const SnakeSeg &cur, const SnakeSeg &next) {
    switch (DirectionTo(cur, prev) | DirectionTo(cur, next)) {
        case Dir::UP | Dir::DOWN:    return 5;
        case Dir::LEFT | Dir::UP:    return 6;
        case Dir::RIGHT | Dir::UP:   return 7;
        case Dir::LEFT | Dir::DOWN:  return 8;
        case Dir::RIGHT | Dir::DOWN: return 9;
    default:           return 4;  // LEFT | RIGHT
    }
}


void drawSnake(SnakeSeg *snake, int snakeLen, Texture2D snakeTex[14], int mapRow, int mapCol, int pixelSize, int screenWidth, int screenHeight) {
    float startX = screenWidth / 2 - pixelSize * mapCol / 2.0;
    float startY = screenHeight / 2 - pixelSize * mapRow / 2.0;
    
    Texture2D tex;
    if (snake[1].x - snake[0].x == 1) tex = snakeTex[0];
    else if (snake[1].x - snake[0].x == -1) tex = snakeTex[1];
    else if (snake[1].y - snake[0].y == 1) tex = snakeTex[2];
    else tex = snakeTex[3];
    DrawTexture(tex, startX + snake[0].y * pixelSize, startY + snake[0].x * pixelSize, WHITE);

    for (int i = 1 ; i < snakeLen - 1 ; i ++) {
        tex = snakeTex[GetBodyTexture(snake[i - 1], snake[i], snake[i + 1])];
        DrawTexture(tex, startX + snake[i].y * pixelSize, startY + snake[i].x * pixelSize, WHITE);
    }

    int end = snakeLen - 1;
    if (snake[end].x - snake[end - 1].x == -1) tex = snakeTex[10];
    else if (snake[end].x - snake[end - 1].x == 1) tex = snakeTex[11];
    else if (snake[end].y - snake[end - 1].y == -1) tex = snakeTex[12];
    else tex = snakeTex[13];
    DrawTexture(tex, startX + snake[end].y * pixelSize, startY + snake[end].x * pixelSize, WHITE);
}

void moveSnake(SnakeSeg *snake, int snakeLen, Dir dir) {
    switch (dir) {
        case Dir::UP:
            
            break;
        case Dir::DOWN:
            break;
    }
}


int main() {
    const int screenWidth = 800;
    const int screenHeight = 450;
    const int pixelSize = 25;
    const int minRow = 5, maxRow = 18, minCol = 5, maxCol = 32;
    int mapRow, mapCol, snakeLen = 3;
    int *map = nullptr;
    SnakeSeg *snake = nullptr;
    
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

    char snakeImgFiles[14][21] = {"resources/headU.png", "resources/headD.png",
                                  "resources/headL.png", "resources/headR.png",
                                  "resources/bodyH.png", "resources/bodyV.png",
                                  "resources/bodyLU.png", "resources/bodyRU.png",
                                  "resources/bodyLD.png", "resources/bodyRD.png",
                                  "resources/tailU.png", "resources/tailD.png",
                                  "resources/tailL.png", "resources/tailR.png",
                                };

    Texture2D snakeTex[14];
    Image image;
    for (int i = 0 ; i < 14 ; i ++) {
        image = LoadImage(snakeImgFiles[i]);     // Loaded in CPU memory (RAM)
        snakeTex[i] = LoadTextureFromImage(image);          // Image converted to texture, GPU memory (VRAM)
        UnloadImage(image);
    }
    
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
                map = new int[mapRow * mapCol]{0};
                snake = new SnakeSeg[mapRow * mapCol]
                    {{mapRow / 2, mapCol / 2},
                     {mapRow / 2, mapCol / 2 - 1},
                     {mapRow / 2, mapCol / 2 - 2}};
            
                status = Status::RUNNING;
            }
            break;
        case Status::RUNNING:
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
            break;
        case Status::RUNNING:
            drawMap(mapRow, mapCol, pixelSize, screenWidth, screenHeight);
            drawSnake(snake, snakeLen, snakeTex, mapRow, mapCol, pixelSize, screenWidth, screenHeight);
            break;
        default:
            break;
        }
        EndDrawing();
    }

    startBtn.unloadTex();
    howToPlayBtn.unloadTex();
    exitBtn.unloadTex();
    doneBtn.unloadTex();
    for (int i = 0 ; i < 14 ; i ++) UnloadTexture(snakeTex[i]);
    if (map != nullptr) delete[] map;
    if (snake != nullptr) delete[] snake;
    CloseWindow();
    return 0;
}