// RepairKit.h - power-up: Repair Kit.
#pragma once
#include "PowerUp.h"

class RepairKit : public PowerUp {
public:
    using PowerUp::PowerUp;
    void apply(PlayerShip& s) const override;
    const char* name() const override { return "Repair Kit"; }
protected:
    Color color() const override { return Color{90, 230, 110, 255}; }
    const char* spriteId() const override { return "powerup_repair"; }
};
