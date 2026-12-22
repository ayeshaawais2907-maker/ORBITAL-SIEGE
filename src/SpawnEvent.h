// SpawnEvent.h - one scheduled spawn inside a wave.
#pragma once

// The first five values index the Spawner's enemy prototypes, in this order.
enum class SpawnKind { Scout, ChaserScout, Bomber, Sniper, Boss, Asteroid, Well };

struct SpawnEvent {
    float time;
    SpawnKind kind;
    float x;
};
