#include "Game.h"
#include <algorithm>
#include <iostream>
#include "../core/AssetPaths.h"
#include "../core/Config.h"
#include "../core/SaveFileException.h"
#include "MenuState.h"

Game::Game()
    : window_(sf::VideoMode(static_cast<unsigned>(Config::kWidth), static_cast<unsigned>(Config::kHeight)),
              "Orbital Siege", sf::Style::Titlebar | sf::Style::Close) {
    window_.setVerticalSyncEnabled(true);

    // Font: our own file first, then common system fonts as a fallback.
    std::vector<std::string> fontPaths = assetPaths("fonts/main.ttf");
    for (const char* sys : {"C:/Windows/Fonts/segoeui.ttf", "C:/Windows/Fonts/arial.ttf",
                            "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", "/System/Library/Fonts/Supplemental/Arial.ttf"})
        fontPaths.push_back(sys);
    fonts_.load("main", fontPaths);

    loadSprites();
    std::cout << "Sounds loaded: " << audio_.loadedCount() << "/" << static_cast<int>(SoundId::Count)
              << (audio_.loadedCount() == 0 ? "  (no 'assets/sounds' folder found: the game will be silent)" : "") << "\n";

    renderer_ = std::make_unique<Renderer>(window_, fonts_.get("main"), textures_);
    try {
        settings_ = saves_.loadSettings();
    } catch (const SaveFileException& e) {
        notice_ = std::string("Settings file was corrupt and has been reset (") + e.what() + ")";
        settings_ = Settings{};
    }
    audio_.setSoundEnabled(settings_.sound);
    audio_.setMusicEnabled(settings_.music);
    states_.push_back(std::make_unique<MenuState>(*this));
}

// Sprites are optional: any that fail to load are drawn as simple shapes instead.
void Game::loadSprites() {
    const char* sprites[] = {"player_fighter", "player_tank", "player_interceptor", "enemy_scout", "enemy_chaser",
                             "enemy_bomber", "enemy_sniper", "enemy_boss", "asteroid",
                             "bullet_blaster_player", "bullet_blaster_enemy", "bullet_pellet_player", "bullet_pellet_enemy",
                             "bullet_missile_player", "bullet_missile_enemy", "bullet_laser_player", "bullet_laser_enemy",
                             "powerup_shield", "powerup_rapid", "powerup_repair", "powerup_salvage"};
    const int total = static_cast<int>(sizeof(sprites) / sizeof(sprites[0]));
    int loaded = 0;
    for (const char* id : sprites) {
        std::string name = id;
        try {
            textures_.load(name, assetPaths("sprites/" + name + ".png"));
            textures_.edit(name).setSmooth(true);
            ++loaded;
        } catch (const ResourceLoadException&) {}
    }
    std::cout << "Sprites loaded: " << loaded << "/" << total
              << (loaded < total ? "  (missing ones use plain shapes; put the 'assets' folder next to the .vcxproj)" : "") << "\n";
}

void Game::push(std::unique_ptr<GameState> s) { pending_.push_back({Pending::Type::Push, std::move(s)}); }
void Game::pop() { pending_.push_back({Pending::Type::Pop, nullptr}); }
void Game::change(std::unique_ptr<GameState> s) { pending_.push_back({Pending::Type::Change, std::move(s)}); }

void Game::applyPending() {
    for (auto& p : pending_) {
        switch (p.type) {
            case Pending::Type::Push: states_.push_back(std::move(p.state)); break;
            case Pending::Type::Pop: if (!states_.empty()) states_.pop_back(); break;
            case Pending::Type::Change: states_.clear(); states_.push_back(std::move(p.state)); break;
        }
    }
    pending_.clear();
}

void Game::run() {
    sf::Clock clock;
    float fpsTimer = 0.f;
    int frames = 0;
    while (window_.isOpen() && !states_.empty()) {
        sf::Event ev;
        while (window_.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed) window_.close();
            else if (!states_.empty()) { states_.back()->handleEvent(ev); applyPending(); }
        }
        if (!window_.isOpen() || states_.empty()) break;

        float dt = std::min(clock.restart().asSeconds(), 0.05f);   // frame-rate independent movement
        fpsTimer += dt; ++frames;
        if (fpsTimer >= 0.5f) { fps_ = frames / fpsTimer; fpsTimer = 0.f; frames = 0; }

        states_.back()->update(dt);
        applyPending();
        if (states_.empty()) break;

        window_.clear(sf::Color(5, 7, 18));
        std::size_t first = states_.size() - 1;
        while (first > 0 && states_[first]->isOverlay()) --first;
        for (std::size_t i = first; i < states_.size(); ++i) states_[i]->draw();
        window_.display();
    }
}
