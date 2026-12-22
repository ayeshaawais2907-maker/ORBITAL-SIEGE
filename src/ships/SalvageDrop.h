// SalvageDrop.h - power-up: scrap that is spent on upgrades between waves.
#pragma once
#include "PowerUp.h"

class SalvageDrop : public PowerUp {
public:
    SalvageDrop(Vec2 pos, int amount);
    void apply(PlayerShip& s) const override;
    const char* name() const override { return "Salvage"; }
    bool isSalvage() const override { return true; }
protected:
    Color color() const override { return Color{255, 190, 50, 255}; }
    const char* spriteId() const override { return "powerup_salvage"; }
private:
    int amount_;
};
