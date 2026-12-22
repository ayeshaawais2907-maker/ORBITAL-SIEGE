// Scout.h - fast, weak enemy; zig-zags, or chases the player when `chaser` is set.
#pragma once
#include "Enemy.h"

class Scout : public Enemy {
public:
    explicit Scout(bool chaser = false);
    std::unique_ptr<Enemy> clone() const override;
    void attack(float dt, ProjectileSpawner& sp) override;
    EnemyType type() const override { return EnemyType::Scout; }
    RenderInfo renderInfo() const override;
private:
    bool chaser_;
};
