#pragma once

#include <raylib.h>
#include "inputManager.hpp"
#include "raymath.h"
#include <algorithm>
#include "gameLogic.hpp"
#include "util.hpp"

extern Texture2D playerTexture;

class Player {
    Vector2 position;
    Rectangle body;
    float width;
    float height;
    float speed;
    int health;

public:
    Player();

    void Update(float deltaTime);

    void Draw() const;

    // Getter so bullets/enemies know where the player is
    Vector2 GetPosition() const { return position; }
};