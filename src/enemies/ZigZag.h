// ZigZag.h - movement pattern: descends while swinging side to side.
#pragma once
#include "MovementPattern.h"

class ZigZag : public MovementPattern {
public:
    ZigZag(float speed, float side, float freq);
    Vec2 velocity(float t, Vec2 pos, Vec2 target) const override;
private:
    float speed_, side_, freq_;
};
