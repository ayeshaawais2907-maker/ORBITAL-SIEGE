// Boss.h - end-of-set boss with three attack phases that unlock as its health drops.
#pragma once
#include "Enemy.h"

class Boss : public Enemy {
public:
    Boss();
    std::unique_ptr<Enemy> clone() const override;
    void attack(float dt, ProjectileSpawner& sp) override;
    EnemyType type() const override { return EnemyType::Boss; }
    RenderInfo renderInfo() const override;
};
