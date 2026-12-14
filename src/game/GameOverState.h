// GameOverState.h - victory / defeat screen with the final score.
#pragma once
#include "../core/Config.h"
#include "../ships/ShipClass.h"
#include "Game.h"
#include "MenuList.h"

// Inheritance: GameOverState reuses the GameState interface and overrides its virtual functions.
class GameOverState : public GameState {
public:
    GameOverState(Game& g, bool won, int score, int wave, int rank, ShipClass ship, GameMode mode);
    void handleEvent(const sf::Event& ev) override;
    void update(float dt) override;
    void draw() override;

private:
// Private data members hide the result details from outside code (encapsulation).
    bool won_;
    int score_, wave_, rank_;
    ShipClass ship_;
    GameMode mode_;
// GameOverState contains and owns its menu widget (composition).
    MenuList menu_;
};
