// PlayState.h - the gameplay screen: feeds input to the World and draws it.
#pragma once
#include <memory>
#include "../world/World.h"
#include "Game.h"

class PlayState : public GameState {
public:
    PlayState(Game& g, ShipClass ship, GameMode mode);
    void handleEvent(const sf::Event& ev) override;
    void update(float dt) override;
    void draw() override;

private:
    ShipClass ship_;
    GameMode mode_;
    std::unique_ptr<World> world_;   // owns the whole simulation
    bool special_{false}, finished_{false};
    int weapon_{-1};
};
