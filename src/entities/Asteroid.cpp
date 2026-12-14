#include "Asteroid.h"
#include "../core/Random.h"

Asteroid::Asteroid(Vec2 pos, float radius)
    : Entity(pos, Vec2{randRange(-40.f, 40.f), randRange(70.f, 140.f)}, radius),
      hp_(static_cast<int>(radius * 1.6f)), spin_(randRange(-60.f, 60.f)) {}

void Asteroid::update(float dt) {
    Entity::update(dt);
    angle_ += spin_ * dt;
}

RenderInfo Asteroid::renderInfo() const {
    RenderInfo r;
    r.shape = ShapeKind::Rock; r.color = Color{130, 120, 110, 255};
    r.w = radius_; r.h = radius_; r.rotation = angle_;
    r.sprite = "asteroid"; r.spriteSize = radius_ * 2.4f;
    return r;
}
