// PlayState.h - the gameplay screen: feeds input to the World and draws it.
#pragma once
#include <memory>
#include "../world/World.h"
#include "Game.h"

// Inheritance: gameplay is one concrete screen implementing the GameState virtual interface.
class PlayState : public GameState {
public:
    PlayState(Game& g, ShipClass ship, GameMode mode);
    void handleEvent(const sf::Event& ev) override;
    void update(float dt) override;
    void draw() override;

private:
    ShipClass ship_;
    GameMode mode_;
// Exclusive ownership: PlayState owns the simulation and destroys it automatically (RAII/composition).
    std::unique_ptr<World> world_;   // owns the whole simulation
// Stores one-frame input flags and the currently selected weapon.
    bool special_{false}, finished_{false};
    int weapon_{-1};
};
