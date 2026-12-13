// Stats.h - plain value type describing a ship class (safely copyable).
#pragma once

struct Stats {
    float speed{300.f};
    int maxHealth{100};
    float damageMul{1.f};
    float fireRateMul{1.f};
};
