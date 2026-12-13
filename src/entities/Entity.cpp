#include "Entity.h"

int Entity::activeCount_ = 0;

Entity::Entity() { ++activeCount_; }
Entity::Entity(Vec2 pos, Vec2 vel, float radius) : pos_(pos), vel_(vel), radius_(radius) { ++activeCount_; }
Entity::~Entity() { --activeCount_; }

void Entity::update(float dt) { pos_ += vel_ * dt; }
void Entity::move(float dx, float dy) { pos_.x += dx; pos_.y += dy; }
void Entity::move(Vec2 d) { move(d.x, d.y); }

std::ostream& operator<<(std::ostream& os, const Entity& e) {
    return os << "Entity(" << e.pos_.x << ", " << e.pos_.y << (e.alive_ ? ", alive)" : ", dead)");
}
