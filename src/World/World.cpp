#include "World.h"
#include <algorithm>
#include <utility>
#include "../core/Config.h"
#include "../core/Random.h"
#include "../ships/RapidFire.h"
#include "../ships/RepairKit.h"
#include "../ships/SalvageDrop.h"
#include "../ships/Shield.h"
#include "CollisionSystem.h"

World::World(ShipClass cls, GameMode mode, Difficulty diff)
    : mode_(mode), player_(std::make_unique<PlayerShip>(cls)), pool_(128),
      waves_(spawner_, entities_, player_.get(), mode, diffMul(diff)) {
    waves_.startWave(1);
    banner_ = 2.2f;
    emitSound(SoundId::WaveStart, 1.f);
}

float World::diffMul(Difficulty d) { return d == Difficulty::Easy ? 0.75f : (d == Difficulty::Hard ? 1.35f : 1.f); }

void World::update(float dt, const InputState& in) {
    if (phase_ != Phase::Playing) return;
    banner_ = std::max(0.f, banner_ - dt);
    ramCooldown_ -= dt;
    const int hpAtStart = player_->health().current();

    // player
    Vec2 m{in.moveX, in.moveY};
    if (m.length() > 1.f) m = m.normalized();
    player_->steer(m);
    if (in.weapon >= 0) player_->selectWeapon(static_cast<std::size_t>(in.weapon));
    if (in.special && player_->useSpecial()) emitSound(SoundId::SpecialAbility, 1.f);
    player_->update(dt);
    if (in.fire) player_->fire(Vec2{0.f, -1.f}, *this);

    // spawning and entity updates
    waves_.update(dt);
    for (auto& e : entities_) e->update(dt);   // polymorphic update of every entity
    rebuildBuckets();
    for (Enemy* e : enemies_) {
        e->attack(dt, *this);
        if (e->position().y > Config::kHeight + 60.f) e->kill();   // slipped past: no reward
    }
    for (Asteroid* a : asteroids_) {
        Vec2 p = a->position();
        if (p.y > Config::kHeight + 80.f || p.x < -120.f || p.x > Config::kWidth + 120.f) a->kill();
    }
    applyGravity(dt);
    for (Projectile* p : projectiles_) {
        p->update(dt);
        Vec2 pos = p->position();
        if (pos.x < -60.f || pos.x > Config::kWidth + 60.f || pos.y < -60.f || pos.y > Config::kHeight + 60.f) p->kill();
    }

    handleCollisions();
    cleanup();
    if (player_->health().current() < hpAtStart) emitSound(SoundId::PlayerHit, 1.f);

    if (player_->health().isDead()) {
        phase_ = Phase::Lost;
        emitSound(SoundId::GameOver, 1.f);
    } else if (waves_.queueEmpty() && enemies_.empty()) {
        score_ += 200 * waves_.wave();   // wave clear bonus
        collectSalvage();
        bool won = mode_ == GameMode::Campaign && waves_.wave() >= waves_.totalWaves();
        phase_ = won ? Phase::Won : Phase::WaveCleared;
        emitSound(won ? SoundId::Victory : SoundId::WaveClear, 1.f);
    }
}

void World::beginNextWave() {
    for (Projectile* p : projectiles_) p->kill();
    for (auto& e : entities_) e->kill();
    cleanup();
    player_->healFraction(0.25f);
    waves_.startWave(waves_.wave() + 1);
    phase_ = Phase::Playing;
    banner_ = 2.2f;
    emitSound(SoundId::WaveStart, 1.f);
}

Projectile* World::acquireProjectile() {
    Projectile* p = pool_.acquire();
    p->revive();
    projectiles_.push_back(p);
    return p;
}

Entity* World::findNearestTarget(Vec2 from, Team shooter) {
    if (shooter == Team::Enemy) return player_.get();
    Entity* best = nullptr;
    float bestD = 1e18f;
    for (Enemy* e : enemies_) {
        if (!e->isAlive() || e->position().y < 0.f) continue;
        float d = (e->position() - from).lengthSq();
        if (d < bestD) { bestD = d; best = e; }
    }
    return best;
}

void World::emitSound(SoundId id, float volume) {
    if (sounds_.size() < 64) sounds_.push_back({id, volume});
}

std::vector<Explosion> World::takeExplosions() { return std::exchange(explosions_, {}); }
std::vector<SoundEvent> World::takeSounds() { return std::exchange(sounds_, {}); }

void World::rebuildBuckets() {
    enemies_.clear(); asteroids_.clear(); powerups_.clear(); wells_.clear();
    for (auto& e : entities_) {
        if (auto* x = dynamic_cast<Enemy*>(e.get())) enemies_.push_back(x);
        else if (auto* a = dynamic_cast<Asteroid*>(e.get())) asteroids_.push_back(a);
        else if (auto* p = dynamic_cast<PowerUp*>(e.get())) powerups_.push_back(p);
        else if (auto* g = dynamic_cast<GravityWell*>(e.get())) wells_.push_back(g);
    }
}

void World::applyGravity(float dt) {
    for (GravityWell* w : wells_) {
        player_->move(w->pullOn(player_->position()) * (140.f * dt));
        for (Enemy* e : enemies_) e->move(w->pullOn(e->position()) * (90.f * dt));
        for (Projectile* p : projectiles_) {
            Vec2 a = w->pullOn(p->position());
            if (a.lengthSq() > 0.f) p->setVelocity(p->velocity() + a * (900.f * dt));   // bends shots
        }
    }
}

void World::explode(Vec2 pos, float size, Color c) { explosions_.push_back({pos, size, c}); }

void World::destroyEnemy(Enemy& e) {
    score_ += e.scoreValue();
    e.markDestroyed();
    explode(e.position(), e.radius() * 2.4f, Color{255, 170, 60, 255});
    bool boss = e.type() == EnemyType::Boss;
    emitSound(boss ? SoundId::BossExplosion : SoundId::Explosion, 1.f);
    entities_.push_back(std::make_unique<SalvageDrop>(e.position(), e.salvageValue()));
    if (boss) {
        for (int i = 0; i < 4; ++i)
            entities_.push_back(std::make_unique<SalvageDrop>(
                e.position() + Vec2{randRange(-60.f, 60.f), randRange(-40.f, 40.f)}, e.salvageValue() / 4));
        entities_.push_back(std::make_unique<RepairKit>(e.position()));
    } else if (randInt(0, 99) < 12) {
        Vec2 p = e.position() + Vec2{randRange(-15.f, 15.f), 0.f};
        switch (randInt(0, 2)) {
            case 0: entities_.push_back(std::make_unique<Shield>(p)); break;
            case 1: entities_.push_back(std::make_unique<RapidFire>(p)); break;
            default: entities_.push_back(std::make_unique<RepairKit>(p));
        }
    }
}

void World::handleCollisions() {
    std::vector<Projectile*> pShots, eShots;
    for (Projectile* p : projectiles_)
        if (p->isAlive()) (p->team() == Team::Player ? pShots : eShots).push_back(p);
    std::vector<PlayerShip*> playerList{player_.get()};

    CollisionSystem::forEachPair(pShots, enemies_, [&](Projectile& p, Enemy& e) {
        if (p.hasHit(&e)) return;
        e.takeDamage(p);
        if (p.piercing()) p.markHit(&e); else p.kill();
        if (e.health().isDead()) destroyEnemy(e);
    });
    CollisionSystem::forEachPair(pShots, asteroids_, [&](Projectile& p, Asteroid& a) {
        if (p.hasHit(&a)) return;
        a.takeDamage(p.damage());
        if (p.piercing()) p.markHit(&a); else p.kill();
        if (a.destroyed()) {
            a.kill(); score_ += 25;
            explode(a.position(), a.radius() * 2.f, Color{190, 170, 150, 255});
            emitSound(SoundId::Explosion, 0.6f);
        }
    });
    CollisionSystem::forEachPair(eShots, playerList, [&](Projectile& p, PlayerShip& s) {
        if (p.hasHit(&s)) return;
        s.takeDamage(p);
        if (p.piercing()) p.markHit(&s); else p.kill();
    });
    CollisionSystem::forEachPair(playerList, enemies_, [&](PlayerShip& s, Enemy& e) {
        if (ramCooldown_ > 0.f) return;
        ramCooldown_ = 0.5f;
        s.takeDamage(e.type() == EnemyType::Boss ? 40 : 25);
        e.takeDamage(60);
        if (e.health().isDead()) destroyEnemy(e);
        else s.move((s.position() - e.position()).normalized() * 40.f);
    });
    CollisionSystem::forEachPair(playerList, asteroids_, [&](PlayerShip& s, Asteroid& a) {
        s.takeDamage(20);
        a.kill();
        explode(a.position(), a.radius() * 2.f, Color{190, 170, 150, 255});
        emitSound(SoundId::Explosion, 0.6f);
    });
    CollisionSystem::forEachPair(playerList, powerups_, [&](PlayerShip& s, PowerUp& p) {
        p.apply(s);   // polymorphic effect
        emitSound(p.isSalvage() ? SoundId::Pickup : SoundId::PowerUp, 1.f);
        p.kill();
    });
}

void World::collectSalvage() {
    for (PowerUp* p : powerups_)
        if (p->isAlive() && p->isSalvage()) p->apply(*player_);
    for (auto& e : entities_) e->kill();
    for (Projectile* p : projectiles_) p->kill();
    cleanup();
}

void World::cleanup() {
    // clear homing targets that are about to be destroyed BEFORE the objects are freed
    for (Projectile* p : projectiles_)
        if (p->target() && !p->target()->isAlive()) p->clearTarget();
    auto pit = std::remove_if(projectiles_.begin(), projectiles_.end(), [&](Projectile* p) {
        if (p->isAlive()) return false;
        pool_.release(p);   // back into the pool, not freed
        return true;
    });
    projectiles_.erase(pit, projectiles_.end());
    entities_.erase(std::remove_if(entities_.begin(), entities_.end(),
                                   [](const std::unique_ptr<Entity>& e) { return !e->isAlive(); }),
                    entities_.end());
    rebuildBuckets();
}
