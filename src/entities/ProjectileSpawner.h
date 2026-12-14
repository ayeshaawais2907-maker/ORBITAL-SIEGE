// ProjectileSpawner.h - interface weapons use to create shots and request sounds, so they
// never need to know about World.
#pragma once
#include "../core/SoundId.h"
#include "Entity.h"
#include "Projectile.h"

class ProjectileSpawner {
public:
    virtual ~ProjectileSpawner() = default;
    virtual Projectile* acquireProjectile() = 0;
    virtual Entity* findNearestTarget(Vec2 from, Team shooterTeam) = 0;
    virtual void emitSound(SoundId id, float volume) = 0;
};
