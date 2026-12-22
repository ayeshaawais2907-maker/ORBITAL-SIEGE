// World.h - the whole simulation: entities, collisions, waves, scoring, win/lose.
// Contains no SFML: the Renderer reads it, the AudioManager plays the events it emits.
#pragma once
#include <memory>
#include <vector>
#include "../core/ObjectPool.h"
#include "../core/Score.h"
#include "../enemies/Enemy.h"
#include "../entities/Asteroid.h"
#include "../entities/GravityWell.h"
#include "../entities/Projectile.h"
#include "../entities/ProjectileSpawner.h"
#include "../ships/PlayerShip.h"
#include "../ships/PowerUp.h"
#include "Explosion.h"
#include "InputState.h"
#include "Phase.h"
#include "SoundEvent.h"
#include "Spawner.h"
#include "WaveManager.h"

class World : public ProjectileSpawner {
public:
    World(ShipClass cls, GameMode mode, Difficulty diff);
    World(const World&) = delete;
    World& operator=(const World&) = delete;

    void update(float dt, const InputState& in);
    void beginNextWave();   // called by the upgrade screen when the player continues

    // ProjectileSpawner
    Projectile* acquireProjectile() override;
    Entity* findNearestTarget(Vec2 from, Team shooter) override;
    void emitSound(SoundId id, float volume) override;

    // read-only access for the renderer / HUD
    const EntityList& entities() const { return entities_; }
    const std::vector<Projectile*>& projectiles() const { return projectiles_; }
    const PlayerShip& player() const { return *player_; }
    PlayerShip& player() { return *player_; }
    const Score& score() const { return score_; }
    Phase phase() const { return phase_; }
    GameMode mode() const { return mode_; }
    int wave() const { return waves_.wave(); }
    int totalWaves() const { return waves_.totalWaves(); }
    bool isBossWave() const { return waves_.isBossWave(waves_.wave()); }
    float banner() const { return banner_; }
    std::size_t pooledInUse() const { return pool_.inUse(); }

    std::vector<Explosion> takeExplosions();   // drains the visual events
    std::vector<SoundEvent> takeSounds();      // drains the audio events

private:
    static float diffMul(Difficulty d);
    void rebuildBuckets();
    void applyGravity(float dt);
    void explode(Vec2 pos, float size, Color c);
    void destroyEnemy(Enemy& e);
    void handleCollisions();
    void collectSalvage();
    void cleanup();

    GameMode mode_;
    std::unique_ptr<PlayerShip> player_;
    ObjectPool<Projectile> pool_;
    EntityList entities_;
    Spawner spawner_;
    WaveManager waves_;

    std::vector<Projectile*> projectiles_;
    std::vector<Enemy*> enemies_;
    std::vector<Asteroid*> asteroids_;
    std::vector<PowerUp*> powerups_;
    std::vector<GravityWell*> wells_;
    std::vector<Explosion> explosions_;
    std::vector<SoundEvent> sounds_;

    Score score_;
    Phase phase_{Phase::Playing};
    float banner_{0.f}, ramCooldown_{0.f};
};
