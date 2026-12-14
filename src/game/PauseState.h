// PauseState.h - overlay shown over the game while paused.
#pragma once
#include "../ships/ShipClass.h"
#include "../core/Config.h"
#include "Game.h"
#include "MenuList.h"

// Inheritance: PauseState implements the GameState interface as an overlay screen.
class PauseState : public GameState {
public:
    PauseState(Game& g, ShipClass ship, GameMode mode);
    void handleEvent(const sf::Event& ev) override;
    void update(float) override {}
    void draw() override;
// Overrides the base behavior so Game knows to keep drawing the screen below the pause menu.
    bool isOverlay() const override { return true; }

private:
    ShipClass ship_;
    GameMode mode_;
// Composition: PauseState owns the menu used to select pause actions.
    MenuList menu_;
};
