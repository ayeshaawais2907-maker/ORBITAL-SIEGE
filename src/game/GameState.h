// GameState.h - abstract game screen (State pattern). Game calls these through a base pointer.
#pragma once
#include <SFML/Graphics.hpp>

class Game;

class GameState {
public:
    explicit GameState(Game& game) : game_(game) {}
    virtual ~GameState() = default;
    virtual void handleEvent(const sf::Event& ev) = 0;
    virtual void update(float dt) = 0;
    virtual void draw() = 0;
    // Overlay states (pause) are drawn on top of the state beneath them.
    virtual bool isOverlay() const { return false; }

protected:
    Game& game_;   // association: the Game outlives every state
};
