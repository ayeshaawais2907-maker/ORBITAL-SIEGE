// FireContext.h - everything a weapon needs to fire one shot.
#pragma once
#include "../core/Vec2.h"
#include "../entities/Team.h"

class ProjectileSpawner;

struct FireContext {
    Vec2 origin;
    Vec2 dir;
    Team team{Team::Player};
    ProjectileSpawner* spawner{nullptr};
    float damageMul{1.f};
    float rateMul{1.f};
};
