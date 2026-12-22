#include "PowerUp.h"

PowerUp::PowerUp(Vec2 pos) : Entity(pos, Vec2{0.f, 90.f}, 13.f) {}

void PowerUp::update(float dt) {
    Entity::update(dt);
    life_ -= dt;
    if (life_ <= 0.f) kill();
}

RenderInfo PowerUp::renderInfo() const {
    RenderInfo r;
    r.shape = ShapeKind::Circle; r.w = radius_; r.h = radius_; r.color = color(); r.glow = true;
    r.sprite = spriteId(); r.spriteSize = radius_ * 2.8f;
    if (r.sprite) r.glow = false;   // the icon has its own glow
    return r;
}
