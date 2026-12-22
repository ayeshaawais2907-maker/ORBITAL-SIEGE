#include "Straight.h"
Straight::Straight(float speed) : speed_(speed) {}
Vec2 Straight::velocity(float, Vec2, Vec2) const { return {0.f, speed_}; }
