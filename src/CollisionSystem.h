// CollisionSystem.h - circle-vs-circle collision tests between ICollidable objects.
#pragma once
#include <vector>
#include "../entities/ICollidable.h"

class CollisionSystem {
public:
    static bool overlaps(const ICollidable& a, const ICollidable& b) {
        float r = a.radius() + b.radius();
        return (a.position() - b.position()).lengthSq() <= r * r;
    }

    // Calls fn(a, b) for every overlapping pair of living entities. If `a` dies inside fn
    // (for example a bullet that hits something) it stops testing against further b's.
    template <typename A, typename B, typename Fn>
    static void forEachPair(const std::vector<A*>& as, const std::vector<B*>& bs, Fn&& fn) {
        for (A* a : as) {
            for (B* b : bs) {
                if (!a->isAlive()) break;
                if (!b->isAlive()) continue;
                if (overlaps(*a, *b)) fn(*a, *b);
            }
        }
    }
};
