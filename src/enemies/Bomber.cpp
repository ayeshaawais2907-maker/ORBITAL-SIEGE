#include "Bomber.h"
#include "../core/Random.h"
#include "../weapons/SpreadShot.h"
#include "Circle.h"

Bomber::Bomber() : Enemy(Vec2{}, 24.f, 70, 250, 12, 3, std::make_unique<Circle>(60.f, 50.f, 1.6f)) {
    addWeapon(std::make_unique<SpreadShot>(2.6f, 7, 3, 260.f, 14.f));
    weapons_[0]->delay(randRange(0.5f, 2.f));
}

std::unique_ptr<Enemy> Bomber::clone() const { return std::make_unique<Bomber>(); }

void Bomber::attack(float, ProjectileSpawner& sp) {
    if (onScreen()) fire(Vec2{0.f, 1.f}, sp);
}

RenderInfo Bomber::renderInfo() const {
    RenderInfo r;
    r.shape = ShapeKind::Diamond; r.w = 50.f; r.h = 46.f;
    r.color = flashed(Color{255, 150, 50, 255});
    r.hpFraction = hpBar();
    r.sprite = "enemy_bomber"; r.spriteSize = 68.f; r.rotation = 180.f; r.flash = flashing();
    return r;
}
