#include "Projectile.h"
#include <algorithm>
#include <cmath>
#include "../core/Config.h"

void Projectile::init(Team t, Vec2 pos, Vec2 vel, int damage, float radius, float life, const RenderInfo& look,
                      bool piercing, Entity* target, float turnRate) {
    team_ = t; pos_ = pos; vel_ = vel; radius_ = radius; damage_ = damage; life_ = life;
    look_ = look; piercing_ = piercing; target_ = target; turn_ = turnRate;
    hit_.clear();
    revive();
}

void Projectile::update(float dt) {
    life_ -= dt;
    if (life_ <= 0.f) { kill(); return; }
    if (target_ && target_->isAlive() && turn_ > 0.f) {   // homing: steer toward the target
        float speed = vel_.length();
        Vec2 desired = (target_->position() - pos_).normalized();
        vel_ = (vel_.normalized() + desired * (turn_ * dt)).normalized() * speed;
    }
    Entity::update(dt);
}

RenderInfo Projectile::renderInfo() const {
    RenderInfo r = look_;
    r.rotation = std::atan2(vel_.x, -vel_.y) * 180.f / Config::kPi;
    return r;
}

bool Projectile::hasHit(const Entity* e) const { return std::find(hit_.begin(), hit_.end(), e) != hit_.end(); }
void Projectile::markHit(const Entity* e) { hit_.push_back(e); }
