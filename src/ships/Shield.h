// Shield.h - power-up: Shield.
#pragma once
#include "PowerUp.h"

class Shield : public PowerUp {
public:
    using PowerUp::PowerUp;
    void apply(PlayerShip& s) const override;
    const char* name() const override { return "Shield"; }
protected:
    Color color() const override { return Color{80, 160, 255, 255}; }
    const char* spriteId() const override { return "powerup_shield"; }
};
