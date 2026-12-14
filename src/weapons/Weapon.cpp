#include "Weapon.h"
#include <algorithm>

Weapon::Weapon(std::string name, float cooldown, int damage)
    : name_(std::move(name)), cooldown_(cooldown), damage_(damage) {}

void Weapon::update(float dt) {
    if (timer_ > 0.f) timer_ -= dt;
}

bool Weapon::tryStart(const FireContext& c) {
    if (timer_ > 0.f) return false;
    timer_ = cooldown_ / std::max(0.1f, c.rateMul);
    return true;
}

int Weapon::scaled(const FireContext& c) const { return std::max(1, static_cast<int>(damage_ * c.damageMul)); }

float Weapon::volumeFor(const FireContext& c, float enemyVolume) { return c.team == Team::Player ? 1.f : enemyVolume; }

RenderInfo Weapon::bulletLook(Team t, float w, float h, ShapeKind s, const char* playerSprite,
                              const char* enemySprite, float spriteSize) {
    RenderInfo r;
    r.shape = s; r.w = w; r.h = h;
    r.sprite = (t == Team::Player) ? playerSprite : enemySprite;
    r.spriteSize = spriteSize;
    r.color = (t == Team::Player) ? Color{120, 230, 255, 255} : Color{255, 110, 70, 255};
    return r;
}
