// GameOverState.h - victory / defeat screen with the final score.
#pragma once
#include "../core/Config.h"
#include "../ships/ShipClass.h"
#include "Game.h"
#include "MenuList.h"

class GameOverState : public GameState {
public:
    GameOverState(Game& g, bool won, int score, int wave, int rank, ShipClass ship, GameMode mode);
    void handleEvent(const sf::Event& ev) override;
    void update(float dt) override;
    void draw() override;

private:
    bool won_;
    int score_, wave_, rank_;
    ShipClass ship_;
    GameMode mode_;
    MenuList menu_;
};
