// Bomber.h - slow, tough enemy that loops in circles and fires spread shots.
#pragma once
#include "Enemy.h"

class Bomber : public Enemy {
public:
    Bomber();
    std::unique_ptr<Enemy> clone() const override;
    void attack(float dt, ProjectileSpawner& sp) override;
    EnemyType type() const override { return EnemyType::Bomber; }
    RenderInfo renderInfo() const override;
};
