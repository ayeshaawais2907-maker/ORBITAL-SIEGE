// ShipClass.h - the three playable ship classes and their fixed data.
#pragma once
#include "../core/Color.h"
#include "../core/Stats.h"

enum class ShipClass { Fighter, Tank, Interceptor };

struct ShipClassInfo {
    const char* name;
    const char* special;
    Stats stats;
    Color color;
};

ShipClassInfo shipClassInfo(ShipClass c);
ShipClass nextShipClass(ShipClass c, int dir);   // cycles through the classes (dir = +1 / -1)
