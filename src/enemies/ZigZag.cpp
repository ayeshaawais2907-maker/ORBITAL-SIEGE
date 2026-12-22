#include "ZigZag.h"
#include <cmath>
ZigZag::ZigZag(float speed, float side, float freq) : speed_(speed), side_(side), freq_(freq) {}
Vec2 ZigZag::velocity(float t, Vec2, Vec2) const { return {side_ * std::cos(freq_ * t), speed_}; }
