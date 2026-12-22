#include "Chase.h"
Chase::Chase(float speed) : speed_(speed) {}
Vec2 Chase::velocity(float, Vec2 pos, Vec2 target) const {
    Vec2 v = (target - pos).normalized() * speed_;
    if (v.y < 30.f) v.y = 30.f;   // never stop or retreat upward
    return v;
}
