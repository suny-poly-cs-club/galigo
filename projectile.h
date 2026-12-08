#pragma once
#include <raylib.h>

struct Projectile {
    Vector2 position;
    float speed = 500.0f;

    void Update(float dt) { position.x += speed * dt; }
    void enemyUpdate(float dt) { position.x -= speed * dt; }

    void Draw() const {
        DrawCircleV(position, 5.0f, YELLOW);
    }

    bool IsOffScreen() const {
        return position.x > GetScreenWidth();
    }

    Rectangle GetHitbox() const
    {
        return Rectangle(position.x - 5.0f, position.y - 5.0f, 10, 10);
    }
};