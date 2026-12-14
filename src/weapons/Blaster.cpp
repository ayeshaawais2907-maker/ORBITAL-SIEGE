#include "Blaster.h"
#include "../entities/ProjectileSpawner.h"

Blaster::Blaster(float cooldown, int damage, float speed) : Weapon("Blaster", cooldown, damage), speed_(speed) {}

bool Blaster::fire(const FireContext& c) {
    if (!tryStart(c)) return false;
    c.spawner->acquireProjectile()->init(c.team, c.origin, c.dir.normalized() * speed_, scaled(c), 5.f, 2.5f,
        bulletLook(c.team, 5.f, 16.f, ShapeKind::Rect, "bullet_blaster_player", "bullet_blaster_enemy", 30.f));
    c.spawner->emitSound(SoundId::BlasterShot, volumeFor(c, 0.2f));
    return true;
}
