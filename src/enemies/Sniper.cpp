#include "Sniper.h"
#include "../core/Random.h"
#include "../weapons/Laser.h"
#include "Strafe.h"

Sniper::Sniper()
    : Enemy(Vec2{}, 18.f, 40, 300, 15, 4, std::make_unique<Strafe>(120.f, 80.f + randRange(0.f, 80.f), 60.f, 0.8f)) {
    addWeapon(std::make_unique<Laser>(2.6f, 15, 700.f));
    weapons_[0]->delay(randRange(1.f, 2.5f));
}

std::unique_ptr<Enemy> Sniper::clone() const { return std::make_unique<Sniper>(); }

void Sniper::attack(float, ProjectileSpawner& sp) {
    if (onScreen()) fire((targetPos() - pos_).normalized(), sp);   // aims at its target
}

RenderInfo Sniper::renderInfo() const {
    RenderInfo r;
    r.shape = ShapeKind::Diamond; r.w = 26.f; r.h = 44.f;
    r.color = flashed(Color{190, 100, 255, 255});
    r.hpFraction = hpBar();
    r.sprite = "enemy_sniper"; r.spriteSize = 56.f; r.rotation = 180.f; r.flash = flashing();
    return r;
}
