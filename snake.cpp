#include "snake.hpp"

#include <cmath>


Texture2D snakeTexture{};

void Snake::update(float dt) {
    time += dt*1.1f;
    body .y = 100.0f*std::sinf(time)+startY;

    //check for projectile hitbox, since it's one shot it doesn't need health.
}

void Snake::draw() {
    DrawTexturePro(snakeTexture,{0,0,static_cast<float>(snakeTexture.width)/3,static_cast<float>(snakeTexture.height)},body, {0,0},0, WHITE);
}

int Snake::getPoints() {
    return 100;
}

bool Snake::damage([[maybe_unused]] int amount) {
    return true;
}
