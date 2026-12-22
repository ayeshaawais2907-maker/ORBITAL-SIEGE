#include "RapidFire.h"
#include "PlayerShip.h"

void RapidFire::apply(PlayerShip& s) const { s.applyRapidFire(8.f); }
