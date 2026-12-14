// Projectile.h - a bullet, pellet, missile or laser shot. Instances are recycled by an ObjectPool.
#pragma once
#include <vector>
#include "Entity.h"

class Projectile : public Entity {
public:
    Projectile() = default;

    void init(Team t, Vec2 pos, Vec2 vel, int damage, float radius, float life, const RenderInfo& look,
              bool piercing = false, Entity* target = nullptr, float turnRate = 0.f);
    void update(float dt) override;
    RenderInfo renderInfo() const override;
    Team team() const override { return team_; }

    int damage() const { return damage_; }
    bool piercing() const { return piercing_; }
    Entity* target() const { return target_; }
    void clearTarget() { target_ = nullptr; }   // association: the target is never owned
    bool hasHit(const Entity* e) const;
    void markHit(const Entity* e);

private:
    Team team_{Team::Player};
    int damage_{1};
    float life_{1.f}, turn_{0.f};
    bool piercing_{false};
    Entity* target_{nullptr};
    RenderInfo look_;
    std::vector<const Entity*> hit_;   // entities a piercing shot has already damaged
};
