// InputState.h - one frame of player input, gathered by PlayState and consumed by World.
#pragma once

struct InputState {
    float moveX{0.f}, moveY{0.f};
    bool fire{false}, special{false};
    int weapon{-1};   // 0..2 to switch weapon, -1 for no change
};
