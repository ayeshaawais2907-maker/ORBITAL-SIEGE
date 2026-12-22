// Enemy.h - abstract enemy ship: a movement strategy plus attack(), clone() and score values.
#pragma once
#include <memory>
#include "../ships/Ship.h"
#include "EnemyType.h"
#include "MovementPattern.h"

class Enemy : public Ship {
public:
    Enemy(Vec2 pos, float radius, int hp, int score, int salvage, int threat, std::unique_ptr<MovementPattern> mv);

    Team team() const override { return Team::Enemy; }
    virtual std::unique_ptr<Enemy> clone() const = 0;            // prototype pattern
    virtual void attack(float dt, ProjectileSpawner& sp) = 0;    // each type attacks differently
    virtual EnemyType type() const = 0;
    void update(float dt) override;

    Enemy& setTarget(const Entity* t);    // association: the target is not owned
    Enemy& scaleHealth(float f);
    Vec2 targetPos() const;

    int scoreValue() const { return score_; }
    int salvageValue() const { return salvage_; }
    int threat() const { return threat_; }
    bool operator<(const Enemy& o) const { return threat_ < o.threat_; }

    void markDestroyed();
    static int totalDestroyed;   // static member: enemies destroyed this session

protected:
    bool onScreen() const;
    float hpBar() const { return health_.fraction() < 1.f ? health_.fraction() : -1.f; }

    std::unique_ptr<MovementPattern> movement_;
    int score_, salvage_, threat_;
    float age_{0.f};
    const Entity* target_{nullptr};
};
