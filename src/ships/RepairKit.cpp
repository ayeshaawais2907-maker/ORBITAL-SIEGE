#include "RepairKit.h"
#include "PlayerShip.h"

void RepairKit::apply(PlayerShip& s) const { s.health().heal(35); }
