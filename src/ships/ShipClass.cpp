#include "ShipClass.h"

ShipClassInfo shipClassInfo(ShipClass c) {
    switch (c) {
        case ShipClass::Fighter:
            return {"Fighter", "Overcharge: weapons fire 80% faster for 4s", Stats{340.f, 100, 1.0f, 1.0f},
                    Color{90, 200, 255, 255}};
        case ShipClass::Tank:
            return {"Tank", "Bulwark: invulnerable for 3s", Stats{240.f, 180, 1.0f, 0.9f}, Color{120, 220, 120, 255}};
        default:
            return {"Interceptor", "Blink Dash: fast invulnerable burst for 1.4s", Stats{450.f, 70, 0.9f, 1.3f},
                    Color{255, 200, 80, 255}};
    }
}

ShipClass nextShipClass(ShipClass c, int dir) { return static_cast<ShipClass>((static_cast<int>(c) + dir + 3) % 3); }
