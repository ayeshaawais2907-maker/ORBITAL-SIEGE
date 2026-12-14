// Asteroid.h - drifting rock hazard that can be shot or rammed.
#pragma once
#include "Entity.h"

class Asteroid : public Entity {
public:
    Asteroid(Vec2 pos, float radius);
    void update(float dt) override;
    RenderInfo renderInfo() const override;
    void takeDamage(int d) { hp_ -= d; }
    bool destroyed() const { return hp_ <= 0; }

private:
    int hp_;
    float spin_, angle_{0.f};
};
