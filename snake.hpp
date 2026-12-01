#pragma once

#include "raylib.h"

extern Texture2D snakeTexture;

struct Snake {
    Rectangle body;
    float startX;
    float startY;
    float time=0;

    static constexpr float W = 100.0;
    static constexpr float H = 100.0;

    Snake(float x, float y) {
        body = {x, y, W, H};
        startX = x,
        startY = y;
    }

    void update(float dt);

    void draw();

    static int getPoints();
    /**Inflict <amount> of damage on the enemy.
     * @param amount The amount of damage to apply to the enemy
     * @return true if the damage killed the enemy
     */
    static bool damage(int amount);
};
