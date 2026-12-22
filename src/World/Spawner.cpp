#include "Spawner.h"
#include "../core/Random.h"
#include "../enemies/Bomber.h"
#include "../enemies/Boss.h"
#include "../enemies/Scout.h"
#include "../enemies/Sniper.h"
#include "../entities/Asteroid.h"
#include "../entities/GravityWell.h"

Spawner::Spawner() {
    prototypes_.push_back(std::make_unique<Scout>(false));
    prototypes_.push_back(std::make_unique<Scout>(true));
    prototypes_.push_back(std::make_unique<Bomber>());
    prototypes_.push_back(std::make_unique<Sniper>());
    prototypes_.push_back(std::make_unique<Boss>());
}

void Spawner::spawn(const SpawnEvent& ev, float hpScale, const Entity* target, EntityList& out) {
    switch (ev.kind) {
        case SpawnKind::Asteroid: {
            float r = randRange(16.f, 38.f);
            out.push_back(std::make_unique<Asteroid>(Vec2{ev.x, -r - 10.f}, r));
            break;
        }
        case SpawnKind::Well:
            out.push_back(std::make_unique<GravityWell>(Vec2{ev.x, -120.f}));
            break;
        default: {
            auto e = prototypes_[static_cast<std::size_t>(ev.kind)]->clone();   // copy of the template
            e->setPosition(Vec2{ev.x, -e->radius() - 10.f});
            e->scaleHealth(hpScale).setTarget(target);
            out.push_back(std::move(e));
        }
    }
}
