#include "Boss.h"
#include "../weapons/HomingMissile.h"
#include "../weapons/Laser.h"
#include "../weapons/SpreadShot.h"
#include "Strafe.h"

Boss::Boss() : Enemy(Vec2{}, 62.f, 600, 2000, 120, 10, std::make_unique<Strafe>(60.f, 120.f, 160.f, 0.5f)) {
    addWeapon(std::make_unique<SpreadShot>(1.6f, 9, 5, 300.f, 12.f));
    addWeapon(std::make_unique<Laser>(1.1f, 14, 750.f));
    addWeapon(std::make_unique<HomingMissile>(3.5f, 20, 260.f, 3.f));
    for (auto& w : weapons_) w->delay(2.f);
}

std::unique_ptr<Enemy> Boss::clone() const { return std::make_unique<Boss>(); }

void Boss::attack(float, ProjectileSpawner& sp) {
    if (pos_.y < 40.f) return;
    float f = health_.fraction();
    Vec2 aim = (targetPos() - pos_).normalized();
    fireWeapon(0, Vec2{0.f, 1.f}, sp);       // phase 1: spread
    if (f < 0.66f) fireWeapon(1, aim, sp);   // phase 2: + aimed laser
    if (f < 0.33f) fireWeapon(2, aim, sp);   // phase 3: + homing missiles
}

RenderInfo Boss::renderInfo() const {
    RenderInfo r;
    r.shape = ShapeKind::Diamond; r.w = 130.f; r.h = 110.f;
    float f = health_.fraction();
    r.color = flashed(f > 0.66f ? Color{200, 50, 60, 255} : (f > 0.33f ? Color{220, 90, 40, 255} : Color{255, 40, 120, 255}));
    r.hpFraction = f;
    r.sprite = "enemy_boss"; r.spriteSize = 170.f; r.rotation = 180.f; r.flash = flashing();
    return r;
}
