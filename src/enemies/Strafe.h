// Strafe.h - movement pattern: descends to a height, then hovers and sways.
#pragma once
#include "MovementPattern.h"

class Strafe : public MovementPattern {
public:
    Strafe(float speed, float holdY, float amp, float freq);
    Vec2 velocity(float t, Vec2 pos, Vec2 target) const override;
private:
    float speed_, holdY_, amp_, freq_;
};
