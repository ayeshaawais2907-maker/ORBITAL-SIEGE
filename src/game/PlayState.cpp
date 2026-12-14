#include "PlayState.h"
#include "../core/SaveFileException.h"
#include "GameOverState.h"
#include "PauseState.h"
#include "UpgradeState.h"

// Creates the World simulation and starts gameplay music; unique_ptr makes PlayState its owner.
PlayState::PlayState(Game& g, ShipClass ship, GameMode mode)
    : GameState(g), ship_(ship), mode_(mode),
      world_(std::make_unique<World>(ship, mode, static_cast<Difficulty>(g.settings().difficulty))) {
    game_.audio().playMusic(AudioManager::Track::Game);
}

// Handles one-time key presses such as pause, special ability, and weapon selection.
void PlayState::handleEvent(const sf::Event& ev) {
    if (ev.type != sf::Event::KeyPressed) return;
    switch (ev.key.code) {
        case sf::Keyboard::Escape: case sf::Keyboard::P: game_.push(std::make_unique<PauseState>(game_, ship_, mode_)); break;
        case sf::Keyboard::LShift: case sf::Keyboard::RShift: special_ = true; break;
        case sf::Keyboard::Num1: case sf::Keyboard::Numpad1: weapon_ = 0; break;
        case sf::Keyboard::Num2: case sf::Keyboard::Numpad2: weapon_ = 1; break;
        case sf::Keyboard::Num3: case sf::Keyboard::Numpad3: weapon_ = 2; break;
        default: break;
    }
}

// Reads held keys, builds an InputState value, advances the simulation, updates effects/audio, and reacts to phase changes.
void PlayState::update(float dt) {
// Lambda wraps SFML's key query so the input expressions below are shorter and consistent.
    auto key = [](sf::Keyboard::Key k) { return sf::Keyboard::isKeyPressed(k); };
    InputState in;
    in.moveX = (key(sf::Keyboard::Right) || key(sf::Keyboard::D) ? 1.f : 0.f) - (key(sf::Keyboard::Left) || key(sf::Keyboard::A) ? 1.f : 0.f);
    in.moveY = (key(sf::Keyboard::Down) || key(sf::Keyboard::S) ? 1.f : 0.f) - (key(sf::Keyboard::Up) || key(sf::Keyboard::W) ? 1.f : 0.f);
    in.fire = key(sf::Keyboard::Space);
    in.special = special_;
    in.weapon = weapon_;
    special_ = false; weapon_ = -1;

// Delegates game rules to World; PlayState coordinates input and presentation rather than implementing simulation rules.
    world_->update(dt, in);
    game_.renderer().updateEffects(*world_, dt, world_->takeExplosions());
// Range-based loop processes sound events emitted by the World; const reference avoids copying each event.
    for (const SoundEvent& s : world_->takeSounds()) game_.audio().play(s.id, s.volume);   // logic emits, audio plays

    if (finished_) return;
    switch (world_->phase()) {
        case Phase::WaveCleared:
            game_.push(std::make_unique<UpgradeState>(game_, *world_));
            break;
        case Phase::Won:
        case Phase::Lost: {
            finished_ = true;
            bool won = world_->phase() == Phase::Won;
            int score = world_->score().value(), rank = 0;
            try {
                rank = game_.saves().addScore({score, toString(mode_), shipClassInfo(ship_).name});
            } catch (const SaveFileException&) {}   // failing to save must never crash the game
            game_.change(std::make_unique<GameOverState>(game_, won, score, world_->wave(), rank, ship_, mode_));
            break;
        }
        default: break;
    }
}

// Delegates drawing to Renderer using the current World data.
void PlayState::draw() {
    Renderer& r = game_.renderer();
    r.drawBackground();
    r.drawWorld(*world_);
    r.drawHud(*world_, game_.settings().showFps, game_.fps());
}
