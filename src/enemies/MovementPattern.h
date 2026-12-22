// MovementPattern.h - abstract strategy: how an enemy moves. Enemies hold one and can swap it.
#pragma once
#include "../core/Vec2.h"

class MovementPattern {
public:
    virtual ~MovementPattern() = default;
    // t = seconds since the enemy spawned; returns the velocity to use this frame
    virtual Vec2 velocity(float t, Vec2 pos, Vec2 target) const = 0;
};
