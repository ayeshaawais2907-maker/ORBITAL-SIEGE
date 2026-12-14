// Blaster.h - single fast bolt.
#pragma once
#include "Weapon.h"

class Blaster : public Weapon {
public:
    explicit Blaster(float cooldown = 0.2f, int damage = 10, float speed = 720.f);
    bool fire(const FireContext& c) override;
private:
    float speed_;
};
