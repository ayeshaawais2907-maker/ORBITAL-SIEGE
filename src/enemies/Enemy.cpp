#include "Enemy.h"
#include <algorithm>
#include "../core/Config.h"

int Enemy::totalDestroyed = 0;

Enemy::Enemy(Vec2 pos, float radius, int hp, int score, int salvage, int threat, std::unique_ptr<MovementPattern> mv)
    : Ship(pos, radius, hp), movement_(std::move(mv)), score_(score), salvage_(salvage), threat_(threat) {}

void Enemy::update(float dt) {
    age_ += dt;
    vel_ = movement_->velocity(age_, pos_, targetPos());   // dynamic binding on the strategy
    Ship::update(dt);
    pos_.x = std::clamp(pos_.x, radius_, Config::kWidth - radius_);
}

Enemy& Enemy::setTarget(const Entity* t) { target_ = t; return *this; }

Enemy& Enemy::scaleHealth(float f) {
    int m = std::max(1, static_cast<int>(health_.max() * f));
    health_.setMax(m);
    health_.heal(m);
    return *this;
}

Vec2 Enemy::targetPos() const { return target_ ? target_->position() : Vec2{pos_.x, Config::kHeight}; }
void Enemy::markDestroyed() { ++totalDestroyed; kill(); }
bool Enemy::onScreen() const { return pos_.y > 20.f && pos_.y < Config::kHeight - 60.f; }
