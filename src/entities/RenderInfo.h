// RenderInfo.h - SFML-free description of how an entity should be drawn. The Renderer reads it.
#pragma once
#include "../core/Color.h"

enum class ShapeKind { Triangle, Rect, Diamond, Circle, Rock, Well };

struct RenderInfo {
    ShapeKind shape{ShapeKind::Circle};
    Color color;
    float w{10.f}, h{10.f};        // Circle/Rock/Well use w as radius
    float rotation{0.f};           // degrees, 0 = pointing up
    float hpFraction{-1.f};        // >= 0 draws a health bar
    bool glow{false};              // shield ring
    const char* sprite{nullptr};   // texture id; the shape above is the fallback if it is missing
    float spriteSize{0.f};         // on-screen size of the sprite in pixels
    bool flash{false};             // hit flash
};
