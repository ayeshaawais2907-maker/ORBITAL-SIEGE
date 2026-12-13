// ICollidable.h - interface used by the CollisionSystem (multiple inheritance, see README).
#pragma once
#include "../core/Vec2.h"

class ICollidable {
public:
    virtual ~ICollidable() = default;
    virtual Vec2 position() const = 0;
    virtual float radius() const = 0;
};
