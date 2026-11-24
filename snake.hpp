#pragma once

#include "raylib.h"

extern Texture2D snakeTexture;

struct Snake {
    Rectangle body;
    float startX;
    float startY;
    double startT;

    static constexpr float W = 100.0;
    static constexpr float H = 100.0;

    Snake(float x, float y) {
        body = {x, y, W, H};
        startX = x,
        startY = y;
        startT = GetTime();
    }

    void update(float dt);

    void draw();
};
