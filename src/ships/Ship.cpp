#include "Ship.h"

Ship::Ship(Vec2 pos, float radius, int maxHp) : Entity(pos, Vec2{}, radius), health_(maxHp) {}

void Ship::takeDamage(int amount) {
    if (amount <= 0 || invulnerable()) return;
    health_.takeDamage(amount);
    hitFlash_ = 0.08f;
}
void Ship::takeDamage(const Projectile& p) { takeDamage(p.damage()); }

void Ship::update(float dt) {
    Entity::update(dt);
    for (auto& w : weapons_) w->update(dt);
    if (hitFlash_ > 0.f) hitFlash_ -= dt;
}

Ship& Ship::addWeapon(std::unique_ptr<Weapon> w) {
    weapons_.push_back(std::move(w));
    return *this;
}

bool Ship::fireWeapon(std::size_t i, Vec2 dir, ProjectileSpawner& sp) {
    if (i >= weapons_.size()) return false;
    FireContext c{pos_ + dir.normalized() * (radius_ + 4.f), dir, team(), &sp, damageMul(), rateMul()};
    return weapons_[i]->fire(c);   // dynamic binding: the actual weapon type decides how to fire
}
bool Ship::fire(Vec2 dir, ProjectileSpawner& sp) { return fireWeapon(current_, dir, sp); }
void Ship::selectWeapon(std::size_t i) {
    if (i < weapons_.size()) current_ = i;
}

Color Ship::flashed(Color c) const { return hitFlash_ > 0.f ? Color{255, 255, 255, c.a} : c; }
