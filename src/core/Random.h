// Random.h - one shared random number generator.
#pragma once
#include <random>

inline std::mt19937& rng() {
    static std::mt19937 gen{std::random_device{}()};
    return gen;
}
inline float randRange(float lo, float hi) { return std::uniform_real_distribution<float>(lo, hi)(rng()); }
inline int randInt(int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng()); }
