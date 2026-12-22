#include "SalvageDrop.h"
#include "PlayerShip.h"

SalvageDrop::SalvageDrop(Vec2 pos, int amount) : PowerUp(pos), amount_(amount) {
    radius_ = 9.f;
    life_ = 20.f;
}
void SalvageDrop::apply(PlayerShip& s) const { s.inventory().addSalvage(amount_); }
