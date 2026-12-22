// Spawner.h - creates enemies by cloning prototypes, and creates hazards.
#pragma once
#include <memory>
#include <vector>
#include "../enemies/Enemy.h"
#include "../entities/Entity.h"
#include "SpawnEvent.h"

class Spawner {
public:
    Spawner();
    void spawn(const SpawnEvent& ev, float hpScale, const Entity* target, EntityList& out);

private:
    std::vector<std::unique_ptr<Enemy>> prototypes_;
};
