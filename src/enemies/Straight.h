// Straight.h - movement pattern: moves straight down.
#pragma once
#include "MovementPattern.h"

class Straight : public MovementPattern {
public:
    explicit Straight(float speed);
    Vec2 velocity(float t, Vec2 pos, Vec2 target) const override;
private:
    float speed_;
};
