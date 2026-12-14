// GravityWell.h - hazard that pulls ships and bends projectiles inside its radius.
#pragma once
#include "Entity.h"

class GravityWell : public Entity {
public:
    explicit GravityWell(Vec2 pos, float pullRadius = 170.f);
    void update(float dt) override;
    Vec2 pullOn(Vec2 p) const;   // pull toward the well, fading to 0 at the edge of its radius
    RenderInfo renderInfo() const override;

private:
    float pull_, life_{16.f};
};
