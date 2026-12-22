#include "Strafe.h"
#include <cmath>
Strafe::Strafe(float speed, float holdY, float amp, float freq) : speed_(speed), holdY_(holdY), amp_(amp), freq_(freq) {}
Vec2 Strafe::velocity(float t, Vec2 pos, Vec2) const {
    return {amp_ * std::cos(freq_ * t), pos.y < holdY_ ? speed_ : 0.f};
}
