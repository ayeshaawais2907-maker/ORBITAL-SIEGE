// Weapon.h - abstract weapon: cooldown handling plus a virtual fire() that each type overrides.
#pragma once
#include <string>
#include "../entities/RenderInfo.h"
#include "FireContext.h"

class Weapon {
public:
    Weapon(std::string name, float cooldown, int damage);
    virtual ~Weapon() = default;

    virtual bool fire(const FireContext& ctx) = 0;   // each weapon fires differently

    void update(float dt);
    bool ready() const { return timer_ <= 0.f; }
    void delay(float t) { timer_ = t; }
    const std::string& name() const { return name_; }
    int damage() const { return damage_; }

protected:
    bool tryStart(const FireContext& c);          // false while on cooldown; otherwise starts it
    int scaled(const FireContext& c) const;       // damage after the shooter's multiplier
    static float volumeFor(const FireContext& c, float enemyVolume);   // enemy shots are quieter
    static RenderInfo bulletLook(Team t, float w, float h, ShapeKind s = ShapeKind::Rect,
                                 const char* playerSprite = nullptr, const char* enemySprite = nullptr,
                                 float spriteSize = 0.f);

    std::string name_;
    float cooldown_;
    int damage_;
    float timer_{0.f};
};
