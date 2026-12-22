// Ship.h - abstract ship: owns Health, Inventory and Weapons (composition).
#pragma once
#include <memory>
#include <vector>
#include "../core/Health.h"
#include "../core/Inventory.h"
#include "../entities/Entity.h"
#include "../entities/Projectile.h"
#include "../entities/ProjectileSpawner.h"
#include "../weapons/Weapon.h"

class Ship : public Entity {
public:
    Ship(Vec2 pos, float radius, int maxHp);
    Ship(const Ship&) = delete;            // a ship owns its weapons, so copying is forbidden
    Ship& operator=(const Ship&) = delete;

    // overloaded takeDamage
    void takeDamage(int amount);
    void takeDamage(const Projectile& p);

    virtual bool invulnerable() const { return false; }
    void update(float dt) override;

    Ship& addWeapon(std::unique_ptr<Weapon> w);
    bool fireWeapon(std::size_t i, Vec2 dir, ProjectileSpawner& sp);
    bool fire(Vec2 dir, ProjectileSpawner& sp);   // fires the selected weapon
    void selectWeapon(std::size_t i);

    const Weapon& weaponAt(std::size_t i) const { return *weapons_.at(i); }
    const Weapon& currentWeapon() const { return *weapons_.at(current_); }
    std::size_t weaponCount() const { return weapons_.size(); }
    std::size_t currentIndex() const { return current_; }

    Health& health() { return health_; }
    const Health& health() const { return health_; }
    Inventory& inventory() { return inventory_; }
    const Inventory& inventory() const { return inventory_; }

protected:
    virtual float damageMul() const { return 1.f; }
    virtual float rateMul() const { return 1.f; }
    bool flashing() const { return hitFlash_ > 0.f; }
    Color flashed(Color c) const;

    Health health_;
    Inventory inventory_;
    std::vector<std::unique_ptr<Weapon>> weapons_;
    std::size_t current_{0};
    float hitFlash_{0.f};
};
