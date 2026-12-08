#include "player.h"


Player::Player()
{
    width = 50.0f;
    height = 60.0f;
    speed = 100.0f;
    position = { 50.0f, (GetScreenHeight() / 2.0f) - (height / 2.0f) };
    body = {position.x,position.y,width,height};
    health = 5;
}

void Player::Update(float deltaT)
{
    Vector2 direction = { 0.0f, 0.0f };

    // if directionInput direction.x/y -= += 1.0f;
    if (controllerStickUp()){
        direction.y -= 2.0f;
    }
    if (controllerStickDown()){
        direction.y += 2.0f;
    }
    if (controllerStickLeft()){
        direction.x -= 2.0f;
    }
    if (controllerStickRight()){
        direction.x += 2.0f;
    }

    //prevent faster diagonal movement
    if (direction.x != 0.0f || direction.y != 0.0f) {
        direction = Vector2Normalize(direction);
    }

    //movement
    position.x += direction.x * speed * deltaT;
    position.y += direction.y * speed * deltaT;

    //clamp to screen bounds (full vertical left quarter)
    float maxX = (GetScreenWidth() * 0.25f) - width;
    float maxY = GetScreenHeight() - height;

    position.x = std::clamp(position.x, 0.0f, maxX);
    position.y = std::clamp(position.y, 0.0f, maxY);

    body.x = position.x;
    body.y = position.y;

    // check for projectile hitbox, if yes decrease health by 1
    if (health == 0)
    {
        //death animation and following sequence
    }

    if (controllerButtonA()) {
        projectiles.push_back({{position.x + width, position.y + height / 2.0f}});
    }

    for (auto& projectile : projectiles) {
        projectile.Update(deltaT);
    }

    std::erase_if(projectiles, [](const Projectile& p) {
        return p.IsOffScreen();
    });
}

void Player::Draw() const
{
    // i don't know what is going on someone please help
    DrawTexturePro(playerTexture, {0,0,static_cast<float>(playerTexture.width),static_cast<float>(playerTexture.height)},body, {0,0},90, WHITE);
    for (const auto& projectile : projectiles)
    {
        projectile.Draw();
    }
}