#include "GameOverState.h"
#include "MenuState.h"
#include "PlayState.h"

namespace {
const Color kGold{255, 215, 80, 255}, kGrey{170, 175, 190, 255};
const float kCx = Config::kWidth / 2.f;
}

GameOverState::GameOverState(Game& g, bool won, int score, int wave, int rank, ShipClass ship, GameMode mode)
    : GameState(g), won_(won), score_(score), wave_(wave), rank_(rank), ship_(ship), mode_(mode),
      menu_(std::vector<std::string>{"Play Again", "Main Menu"}, kCx, 480.f, 56.f) {
    game_.audio().stopMusic();   // the victory / defeat jingle plays on its own
}

void GameOverState::handleEvent(const sf::Event& ev) {
    if (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::Escape) {
        game_.change(std::make_unique<MenuState>(game_));
        return;
    }
    MenuAction a = menu_.handleEvent(ev, game_.audio());
    if (a.index == 0 && a.dir == 0) game_.change(std::make_unique<PlayState>(game_, ship_, mode_));
    else if (a.index == 1 && a.dir == 0) game_.change(std::make_unique<MenuState>(game_));
}

void GameOverState::update(float dt) { game_.renderer().updateStars(dt); }

void GameOverState::draw() {
    Renderer& r = game_.renderer();
    r.drawBackground();
    r.drawText(won_ ? "STATION SAVED - VICTORY!" : "SHIP DESTROYED", kCx, 140.f, 60, won_ ? Color{120, 255, 160, 255} : Color{255, 90, 90, 255});
    r.drawText("Final score: " + std::to_string(score_), kCx, 245.f, 40, kGold);
    r.drawText(std::string(toString(mode_)) + " - " + shipClassInfo(ship_).name + " - reached wave " + std::to_string(wave_),
               kCx, 305.f, 24, kGrey);
    if (rank_ > 0) r.drawText("New high score!  Rank #" + std::to_string(rank_), kCx, 360.f, 28, Color{120, 220, 255, 255});
    menu_.draw(r);
}
