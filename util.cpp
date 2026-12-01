#include "util.hpp"
bool collides(const Rectangle& a, const Rectangle& b) {
    return a.x <= b.x+b.width &&
    a.x+a.width >= b.x &&
    a.y <= b.y+b.height &&
    a.y+a.height >= b.y;
}

bool operator^(const Rectangle& a, const Rectangle& b) {
    return collides(a, b);
}
