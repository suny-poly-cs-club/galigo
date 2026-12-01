#pragma once
#include <raylib.h>

bool collides(const Rectangle& a, const Rectangle& b);
bool operator^(const Rectangle& a, const Rectangle& b);

