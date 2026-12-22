#include "PlayerShip.h"
#include <algorithm>
#include "../core/Config.h"
#include "../weapons/Blaster.h"
#include "../weapons/HomingMissile.h"
#include "../weapons/SpreadShot.h"

PlayerShip::PlayerShip(ShipClass cls)
    : Ship(Vec2{Config::kWidth / 2.f, Config::kHeight - 100.f}, 16.f, shipClassInfo(cls).stats.maxHealth),
      cls_(cls), stats_(shipClassInfo(cls).stats) {
    // The weapon system differs per class.
    switch (cls) {
        case ShipClass::Fighter:
            addWeapon(std::make_unique<Blaster>(0.20f, 10)).addWeapon(std::make_unique<SpreadShot>(0.45f, 6, 5))
                .addWeapon(std::make_unique<HomingMissile>(0.8f, 25));
            break;
        case ShipClass::Tank:
            addWeapon(std::make_unique<Blaster>(0.30f, 16)).addWeapon(std::make_unique<SpreadShot>(0.60f, 8, 7))
                .addWeapon(std::make_unique<HomingMissile>(1.0f, 40));
            break;
        default:
            addWeapon(std::make_unique<Blaster>(0.12f, 7)).addWeapon(std::make_unique<SpreadShot>(0.30f, 5, 3))
                .addWeapon(std::make_unique<HomingMissile>(0.6f, 18));
    }
    upgrades_.emplace_back("Hull Plating", "+25 maximum hull", 40, 5);
    upgrades_.emplace_back("Engines", "+8% ship speed", 30, 5);
    upgrades_.emplace_back("Weapon Power", "+15% weapon damage", 50, 5);
    upgrades_.emplace_back("Reactor", "+10% rate of fire", 40, 5);
}

void PlayerShip::update(float dt) {
    float mult = (cls_ == ShipClass::Interceptor && specialTimer_ > 0.f) ? 2.2f : 1.f;
    vel_ = steer_ * (speed() * mult);
    Ship::update(dt);
    pos_.x = std::clamp(pos_.x, radius_, Config::kWidth - radius_);
    pos_.y = std::clamp(pos_.y, radius_, Config::kHeight - radius_);
    shieldTimer_ -= dt; rapidTimer_ -= dt; specialTimer_ -= dt; specialCooldown_ -= dt;
}

bool PlayerShip::useSpecial() {
    if (!specialReady()) return false;
    specialTimer_ = (cls_ == ShipClass::Fighter) ? 4.f : (cls_ == ShipClass::Tank ? 3.f : 1.4f);
    specialCooldown_ = kSpecialCooldown;
    return true;
}
float PlayerShip::specialCharge() const { return std::clamp(1.f - specialCooldown_ / kSpecialCooldown, 0.f, 1.f); }

void PlayerShip::applyShield(float secs) { shieldTimer_ = std::max(shieldTimer_, secs); }
void PlayerShip::applyRapidFire(float secs) { rapidTimer_ = std::max(rapidTimer_, secs); }
void PlayerShip::healFraction(float f) { health_.heal(static_cast<int>(health_.max() * f)); }

bool PlayerShip::buyUpgrade(std::size_t i) {
    if (i >= upgrades_.size() || !upgrades_[i].purchase(inventory_)) return false;
    health_.setMax(stats_.maxHealth + 25 * upgrades_[0].level());
    return true;
}

float PlayerShip::speed() const { return stats_.speed * (1.f + 0.08f * upgrades_[1].level()); }

bool PlayerShip::invulnerable() const {
    return shieldTimer_ > 0.f || (specialTimer_ > 0.f && cls_ != ShipClass::Fighter);
}

float PlayerShip::damageMul() const { return stats_.damageMul * (1.f + 0.15f * upgrades_[2].level()); }
float PlayerShip::rateMul() const {
    float m = stats_.fireRateMul * (1.f + 0.10f * upgrades_[3].level());
    if (rapidTimer_ > 0.f) m *= 1.8f;
    if (specialTimer_ > 0.f && cls_ == ShipClass::Fighter) m *= 1.8f;
    return m;
}

RenderInfo PlayerShip::renderInfo() const {
    RenderInfo r;
    r.shape = ShapeKind::Triangle; r.w = 34.f; r.h = 42.f;
    r.color = flashed(shipClassInfo(cls_).color);
    r.glow = invulnerable();
    r.flash = flashing();
    switch (cls_) {
        case ShipClass::Fighter: r.sprite = "player_fighter"; r.spriteSize = 58.f; break;
        case ShipClass::Tank: r.sprite = "player_tank"; r.spriteSize = 66.f; break;
        default: r.sprite = "player_interceptor"; r.spriteSize = 56.f;
    }
    return r;
}
