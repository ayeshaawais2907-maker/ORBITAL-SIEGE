// RapidFire.h - power-up: Rapid Fire.
#pragma once
#include "PowerUp.h"

class RapidFire : public PowerUp {
public:
    using PowerUp::PowerUp;
    void apply(PlayerShip& s) const override;
    const char* name() const override { return "Rapid Fire"; }
protected:
    Color color() const override { return Color{255, 230, 80, 255}; }
    const char* spriteId() const override { return "powerup_rapid"; }
};
