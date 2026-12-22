#include "Shield.h"
#include "PlayerShip.h"

void Shield::apply(PlayerShip& s) const { s.applyShield(5.f); }
