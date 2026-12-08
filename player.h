#pragma once

#include <raylib.h>
#include "inputManager.hpp"
#include "raymath.h"
#include <algorithm>
#include <format>

#include "gameLogic.hpp"
#include "util.hpp"
#include <vector>
#include "projectile.h"

extern Texture2D playerTexture;

class Player {
    Vector2 position;
    Rectangle body;
    float width;
    float height;
    float speed;
    float fireCooldown = 0.0f;
    int health;
    std::vector<Projectile> projectiles;

public:
    Player();

    void Update(float deltaTime);

    void Draw() const;

    // Getter so bullets/enemies know where the player is
    Vector2 GetPosition() const { return position; }
};
