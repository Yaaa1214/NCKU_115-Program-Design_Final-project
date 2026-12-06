#include <string>
#ifndef RAYLIB_H
#include "raylib.h"
#endif

#ifndef ENUMS_HPP
#include "enums.hpp"
#endif

class Button {
public:
    std::string texFile;
    Rectangle sourceRec, btnRec;
    Button(std::string texFile) :
        texFile(texFile) {}
    
    Texture2D tex;
    void init(float x, float y) {
        tex = LoadTexture(texFile.c_str());
        sourceRec = {0, 0, (float) tex.width, tex.height / 3.0f};
        btnRec = {x, y, (float)tex.width, tex.height / 3.0f};
    }

    int btnState;
    bool handle() {
        Vector2 mousePoint = GetMousePosition();
        bool btnAction = false;

        if (CheckCollisionPointRec(mousePoint, btnRec)) {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) btnState = 2;
            else btnState = 1;

            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) btnAction = true;
        } else btnState = 0;

        sourceRec.y = btnState * 100;
        return btnAction;
    }
    
    void render() {
        DrawTextureRec(tex, sourceRec, (Vector2) { btnRec.x, btnRec.y }, WHITE);
    }

    void unloadTex() {
        UnloadTexture(tex);
    }
};
