// Chase.h - movement pattern: homes in on the target.
#pragma once
#include "MovementPattern.h"

class Chase : public MovementPattern {
public:
    explicit Chase(float speed);
    Vec2 velocity(float t, Vec2 pos, Vec2 target) const override;
private:
    float speed_;
};
