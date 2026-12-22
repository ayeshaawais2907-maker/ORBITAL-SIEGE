// WaveManager.h - builds each wave's spawn schedule and scales difficulty.
#pragma once
#include <vector>
#include "../core/Config.h"
#include "../entities/Entity.h"
#include "Spawner.h"
#include "SpawnEvent.h"

class WaveManager {
public:
    // Aggregation: references the Spawner and the world's entity list, owns neither.
    WaveManager(Spawner& spawner, EntityList& list, const Entity* target, GameMode mode, float hpMul);

    void startWave(int n);
    void update(float dt);
    bool isBossWave(int n) const;
    bool queueEmpty() const { return queue_.empty(); }
    int wave() const { return wave_; }
    int totalWaves() const;
    float hpScale() const;

private:
    Spawner& spawner_;
    EntityList& list_;
    const Entity* target_;
    GameMode mode_;
    float hpMul_;
    int wave_{0};
    float time_{0.f};
    std::vector<SpawnEvent> queue_;   // sorted latest-first so pop_back() is the next event
};
