#include "WaveManager.h"
#include <algorithm>
#include "../core/Random.h"

WaveManager::WaveManager(Spawner& spawner, EntityList& list, const Entity* target, GameMode mode, float hpMul)
    : spawner_(spawner), list_(list), target_(target), mode_(mode), hpMul_(hpMul) {}

void WaveManager::startWave(int n) {
    wave_ = n; time_ = 0.f; queue_.clear();
    const float W = Config::kWidth;
    auto add = [&](float t, SpawnKind k, float x = -1.f) {
        queue_.push_back({t, k, x < 0.f ? randRange(60.f, W - 60.f) : x});
    };
    bool boss = isBossWave(n);
    int count = boss ? std::min(12, 3 + n / 2) : std::min(30, 5 + 2 * n);
    float gap = std::max(0.5f, 1.4f - 0.05f * n);
    for (int i = 0; i < count; ++i) {
        int r = randInt(0, 99);
        SpawnKind k = SpawnKind::Scout;
        if (n >= 4 && r < 15) k = SpawnKind::Sniper;
        else if (n >= 2 && r < 40) k = SpawnKind::Bomber;
        else if (n >= 3 && r < 55) k = SpawnKind::ChaserScout;
        add(1.f + i * gap, k);
    }
    if (boss) add(2.f, SpawnKind::Boss, W / 2.f);
    if (n >= 2) {
        int asteroids = std::min(2 + n / 2, 8);
        for (int i = 0; i < asteroids; ++i) add(randRange(2.f, 2.f + count * gap), SpawnKind::Asteroid);
    }
    if (n >= 4) {
        int wells = n >= 7 ? 2 : 1;
        for (int i = 0; i < wells; ++i) add(5.f + 9.f * i, SpawnKind::Well);
    }
    std::sort(queue_.begin(), queue_.end(), [](const SpawnEvent& a, const SpawnEvent& b) { return a.time > b.time; });
}

void WaveManager::update(float dt) {
    time_ += dt;
    while (!queue_.empty() && queue_.back().time <= time_) {
        spawner_.spawn(queue_.back(), hpScale(), target_, list_);
        queue_.pop_back();
    }
}

bool WaveManager::isBossWave(int n) const {
    return n % (mode_ == GameMode::Campaign ? Config::kCampaignBossEvery : Config::kEndlessBossEvery) == 0;
}
int WaveManager::totalWaves() const { return mode_ == GameMode::Campaign ? Config::kCampaignWaves : 0; }
float WaveManager::hpScale() const { return (1.f + 0.12f * (wave_ - 1)) * hpMul_; }   // difficulty scaling
