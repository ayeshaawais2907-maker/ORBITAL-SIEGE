// Sniper.h - hovers near the top and fires an aimed laser at its target.
#pragma once
#include "Enemy.h"

class Sniper : public Enemy {
public:
    Sniper();
    std::unique_ptr<Enemy> clone() const override;
    void attack(float dt, ProjectileSpawner& sp) override;
    EnemyType type() const override { return EnemyType::Sniper; }
    RenderInfo renderInfo() const override;
};
