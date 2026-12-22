// PlayerShip.h - the ship the player flies: classes, special ability and upgrades.
#pragma once
#include <vector>
#include "../core/Stats.h"
#include "../core/Upgrade.h"
#include "Ship.h"
#include "ShipClass.h"

class PlayerShip : public Ship {
public:
    explicit PlayerShip(ShipClass cls);
    PlayerShip(const PlayerShip&) = delete;
    PlayerShip& operator=(const PlayerShip&) = delete;

    Team team() const override { return Team::Player; }
    void steer(Vec2 dir) { steer_ = dir; }
    void update(float dt) override;

    bool useSpecial();                 // true if the ability was activated
    bool specialReady() const { return specialCooldown_ <= 0.f && specialTimer_ <= 0.f; }
    float specialCharge() const;       // 0..1 recharge progress

    void applyShield(float secs);
    void applyRapidFire(float secs);
    void healFraction(float f);

    bool buyUpgrade(std::size_t i);
    const std::vector<Upgrade>& upgrades() const { return upgrades_; }

    float speed() const;
    ShipClass shipClass() const { return cls_; }
    bool invulnerable() const override;
    RenderInfo renderInfo() const override;

protected:
    float damageMul() const override;
    float rateMul() const override;

private:
    static constexpr float kSpecialCooldown = 12.f;
    ShipClass cls_;
    Stats stats_;
    std::vector<Upgrade> upgrades_;
    Vec2 steer_;
    float shieldTimer_{0.f}, rapidTimer_{0.f}, specialTimer_{0.f}, specialCooldown_{0.f};
};
