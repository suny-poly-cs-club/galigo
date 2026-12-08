#pragma once
#include <raylib.h>

constexpr int SCREEN_WIDTH = 1280;
constexpr int SCREEN_HEIGHT = 1024;

bool collides(const Rectangle& a, const Rectangle& b);
bool operator^(const Rectangle& a, const Rectangle& b);

