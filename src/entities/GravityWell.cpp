#include "GravityWell.h"
#include "../core/Config.h"

GravityWell::GravityWell(Vec2 pos, float pullRadius) : Entity(pos, Vec2{0.f, 22.f}, 0.f), pull_(pullRadius) {}

void GravityWell::update(float dt) {
    Entity::update(dt);
    life_ -= dt;
    if (life_ <= 0.f || pos_.y > Config::kHeight + pull_) kill();
}

Vec2 GravityWell::pullOn(Vec2 p) const {
    Vec2 d = pos_ - p;
    float dist = d.length();
    if (dist > pull_ || dist < 1.f) return Vec2{};
    return d.normalized() * (1.f - dist / pull_);
}

RenderInfo GravityWell::renderInfo() const {
    RenderInfo r;
    r.shape = ShapeKind::Well; r.color = Color{170, 90, 255, 255};
    r.w = pull_; r.h = pull_;
    return r;
}
