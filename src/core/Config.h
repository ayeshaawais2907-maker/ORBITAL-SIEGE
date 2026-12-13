// Config.h - global game constants and the two game-wide enums.
#pragma once

namespace Config {
constexpr float kWidth = 1000.f;
constexpr float kHeight = 720.f;
constexpr int kCampaignWaves = 9;      // a boss ends every set of 3 waves
constexpr int kCampaignBossEvery = 3;
constexpr int kEndlessBossEvery = 5;
constexpr float kPi = 3.14159265358979f;
}  // namespace Config

enum class GameMode { Campaign, Endless };
enum class Difficulty { Easy = 0, Normal = 1, Hard = 2 };

inline const char* toString(GameMode m) { return m == GameMode::Campaign ? "Campaign" : "Endless"; }
inline const char* toString(Difficulty d) {
    switch (d) {
        case Difficulty::Easy: return "Easy";
        case Difficulty::Hard: return "Hard";
        default: return "Normal";
    }
}
