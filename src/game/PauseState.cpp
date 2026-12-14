#include "PauseState.h"
#include "MenuState.h"
#include "PlayState.h"

namespace {
const float kCx = Config::kWidth / 2.f;
}

// Stores the current ship/mode and creates the pause menu.
PauseState::PauseState(Game& g, ShipClass ship, GameMode mode)
    : GameState(g), ship_(ship), mode_(mode),
      menu_(std::vector<std::string>{"Resume", "Restart", "Quit to Menu"}, kCx, 330.f, 56.f) {}

// Escape/P resumes by popping the overlay; other choices restart or return to the main menu.
void PauseState::handleEvent(const sf::Event& ev) {
    if (ev.type == sf::Event::KeyPressed && (ev.key.code == sf::Keyboard::Escape || ev.key.code == sf::Keyboard::P)) {
        game_.pop();
        return;
    }
    MenuAction a = menu_.handleEvent(ev, game_.audio());
    if (a.index == 0) game_.pop();
    else if (a.index == 1) game_.change(std::make_unique<PlayState>(game_, ship_, mode_));
    else if (a.index == 2) game_.change(std::make_unique<MenuState>(game_));
}

// Draws a dim layer over the game underneath, then draws the pause title and options.
void PauseState::draw() {
    Renderer& r = game_.renderer();
    r.dim(160);
    r.drawText("PAUSED", kCx, 220.f, 64, Color{255, 255, 255, 255});
    menu_.draw(r);
}
