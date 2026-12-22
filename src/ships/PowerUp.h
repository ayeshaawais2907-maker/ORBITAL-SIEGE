// PowerUp.h - abstract falling pickup; each subclass applies a different effect.
#pragma once
#include "../entities/Entity.h"

class PlayerShip;

class PowerUp : public Entity {
public:
    explicit PowerUp(Vec2 pos);
    void update(float dt) override;
    RenderInfo renderInfo() const override;

    virtual void apply(PlayerShip& ship) const = 0;   // polymorphic effect
    virtual const char* name() const = 0;
    virtual bool isSalvage() const { return false; }

protected:
    virtual Color color() const = 0;
    virtual const char* spriteId() const { return nullptr; }
    float life_{12.f};
};
