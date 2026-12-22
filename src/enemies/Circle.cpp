#include "Circle.h"
#include <cmath>
Circle::Circle(float drift, float radius, float omega) : drift_(drift), r_(radius), w_(omega) {}
Vec2 Circle::velocity(float t, Vec2, Vec2) const {
    return {r_ * w_ * std::cos(w_ * t), drift_ - r_ * w_ * std::sin(w_ * t)};
}
