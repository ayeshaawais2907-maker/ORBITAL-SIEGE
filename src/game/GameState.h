// GameState.h - abstract game screen (State pattern). Game calls these through a base pointer.
#pragma once
#include <SFML/Graphics.hpp>

class Game;

// Abstract base class for every screen; this is the common interface used by the State design pattern.
class GameState {
public:
    explicit GameState(Game& game) : game_(game) {}
// Virtual destructor ensures the correct derived destructor runs when deleting through GameState*.
    virtual ~GameState() = default;
// Pure virtual function: every concrete screen must provide its own event handling (abstraction/polymorphism).
    virtual void handleEvent(const sf::Event& ev) = 0;
// Pure virtual update contract: each screen decides how it changes over time.
    virtual void update(float dt) = 0;
// Pure virtual drawing contract: each screen implements its own appearance.
    virtual void draw() = 0;
    // Overlay states (pause) are drawn on top of the state beneath them.
    virtual bool isOverlay() const { return false; }

protected:
// Reference association: the state can use Game but does not own it; Game outlives its states.
    Game& game_;   // association: the Game outlives every state
};
