// PauseState.h - overlay shown over the game while paused.
#pragma once
#include "../ships/ShipClass.h"
#include "../core/Config.h"
#include "Game.h"
#include "MenuList.h"

class PauseState : public GameState {
public:
    PauseState(Game& g, ShipClass ship, GameMode mode);
    void handleEvent(const sf::Event& ev) override;
    void update(float) override {}
    void draw() override;
    bool isOverlay() const override { return true; }

private:
    ShipClass ship_;
    GameMode mode_;
    MenuList menu_;
};
