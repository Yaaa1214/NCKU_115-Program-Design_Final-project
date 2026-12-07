// This file is modified from a Raylib example by Claude Sonnet 5.5 and have been modified by swanjeng.
#include <string>

#ifndef RAYLIB_H
#include "raylib.h"
#endif

class textBox {
public:
    textBox(float x, float y, size_t maxChars, bool numericOnly = false)
        : bounds{x, y, 225, 50},
        maxChars(maxChars),
        numericOnly(numericOnly) {}

    void handle() {
        updateFocus();
        if (!focused) return;

        appendTypedChars();
        if (IsKeyPressed(KEY_BACKSPACE) && !text.empty()) text.pop_back();
    }

    void render() {
        DrawRectangleRec(bounds, LIGHTGRAY);
        DrawRectangleLinesEx(bounds, 1, focused ? RED : DARKGRAY);
        DrawText(
            text.c_str(),
            (int)bounds.x + 5,
            (int)bounds.y + 8,
            40,
            focused ? MAROON : GRAY
        );
    }

    std::string getVal() {
        return text;
    }

private:
    Rectangle bounds;
    size_t maxChars;
    bool numericOnly;
    std::string text;
    bool focused = false;

    void updateFocus() {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            focused = CheckCollisionPointRec(GetMousePosition(), bounds);
        }
    }

    void appendTypedChars() {
        for (int key = GetCharPressed(); key > 0; key = GetCharPressed()) {
            if (text.size() < maxChars && isAcceptedChar(key)) {
                text.push_back((char)(key));
            }
        }
    }

    bool isAcceptedChar(int key) {
        if (numericOnly) return key >= '0' && key <= '9';
        return key >= ' ' && key <= '~';
    }
};