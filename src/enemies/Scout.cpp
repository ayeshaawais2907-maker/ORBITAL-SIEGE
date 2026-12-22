#include "Scout.h"
#include "../core/Random.h"
#include "../weapons/Blaster.h"
#include "Chase.h"
#include "ZigZag.h"

Scout::Scout(bool chaser)
    : Enemy(Vec2{}, 14.f, 20, 100, 5, 1,
            chaser ? std::unique_ptr<MovementPattern>(std::make_unique<Chase>(150.f))
                   : std::unique_ptr<MovementPattern>(std::make_unique<ZigZag>(120.f, 140.f, 2.2f))),
      chaser_(chaser) {
    addWeapon(std::make_unique<Blaster>(1.8f, 8, 320.f));
    weapons_[0]->delay(randRange(0.3f, 1.8f));   // enemies do not all fire in sync
}

std::unique_ptr<Enemy> Scout::clone() const { return std::make_unique<Scout>(chaser_); }

void Scout::attack(float, ProjectileSpawner& sp) {
    if (onScreen()) fire(Vec2{0.f, 1.f}, sp);
}

RenderInfo Scout::renderInfo() const {
    RenderInfo r;
    r.shape = ShapeKind::Triangle; r.w = 28.f; r.h = 30.f; r.rotation = 180.f;
    r.color = flashed(chaser_ ? Color{255, 120, 200, 255} : Color{240, 90, 80, 255});
    r.hpFraction = hpBar();
    r.sprite = chaser_ ? "enemy_chaser" : "enemy_scout"; r.spriteSize = 42.f; r.flash = flashing();
    return r;
}
