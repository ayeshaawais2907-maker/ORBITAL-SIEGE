// Circle.h - movement pattern: loops in circles while drifting down.
#pragma once
#include "MovementPattern.h"

class Circle : public MovementPattern {
public:
    Circle(float drift, float radius, float omega);
    Vec2 velocity(float t, Vec2 pos, Vec2 target) const override;
private:
    float drift_, r_, w_;
};
