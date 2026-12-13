// Entity.h - abstract base class of everything that exists in the game world.
#pragma once
#include <memory>
#include <ostream>
#include <vector>
#include "../core/Vec2.h"
#include "ICollidable.h"
#include "RenderInfo.h"
#include "Team.h"

class Entity : public ICollidable {
public:
    Entity();
    Entity(Vec2 pos, Vec2 vel, float radius);
    Entity(const Entity&) = delete;
    Entity& operator=(const Entity&) = delete;
    ~Entity() override;   // virtual (inherited), so deleting through Entity* is safe

    virtual void update(float dt);
    virtual RenderInfo renderInfo() const = 0;
    virtual Team team() const { return Team::Neutral; }

    Vec2 position() const override { return pos_; }
    float radius() const override { return radius_; }
    const Vec2& velocity() const { return vel_; }

    // chained setters (return *this)
    Entity& setPosition(Vec2 p) { pos_ = p; return *this; }
    Entity& setVelocity(Vec2 v) { vel_ = v; return *this; }

    // overloaded move
    void move(float dx, float dy);
    void move(Vec2 d);

    bool isAlive() const { return alive_; }
    void kill() { alive_ = false; }
    void revive() { alive_ = true; }

    static int activeCount() { return activeCount_; }   // static member: live Entity objects

    friend std::ostream& operator<<(std::ostream& os, const Entity& e);   // debug output

protected:
    Vec2 pos_;
    Vec2 vel_;
    float radius_{0.f};
    bool alive_{true};

private:
    static int activeCount_;
};

using EntityList = std::vector<std::unique_ptr<Entity>>;
