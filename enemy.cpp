#include "enemy.hpp"

std::vector<Enemy> enemies{};

void addEnemy(Enemy e) {
    enemies.push_back(e);
}

void updateEnemies(float dt) {
    for (Enemy& enemy: enemies) {
        std::visit([dt](auto& x){ x.update(dt); }, enemy);
    }
}

void drawEnemies() {
    for (Enemy& enemy: enemies) {
        std::visit([](auto& x){ x.draw(); }, enemy);
    }
}
