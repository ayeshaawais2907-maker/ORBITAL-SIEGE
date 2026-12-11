// Game.h - main loop, timing and the stack of game states.
#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <vector>
#include "../audio/AudioManager.h"
#include "../core/ResourceManager.h"
#include "../graphics/Renderer.h"
#include "../save/SaveManager.h"
#include "../ships/ShipClass.h"
#include "GameState.h"

class Game {
public:
    Game();   // may throw ResourceLoadException (no usable font)
    void run();

    // State changes are deferred until the current handler returns, so a state can safely
    // request its own replacement.
    void push(std::unique_ptr<GameState> s);
    void pop();
    void change(std::unique_ptr<GameState> s);   // replaces the entire stack
    void quit() { window_.close(); }

    sf::RenderWindow& window() { return window_; }
    Renderer& renderer() { return *renderer_; }
    AudioManager& audio() { return audio_; }
    SaveManager& saves() { return saves_; }
    Settings& settings() { return settings_; }
    ShipClass& selectedShip() { return selectedShip_; }
    const std::string& notice() const { return notice_; }
    float fps() const { return fps_; }

private:
    struct Pending {
        enum class Type { Push, Pop, Change } type;
        std::unique_ptr<GameState> state;
    };
    void applyPending();
    void loadSprites();

    sf::RenderWindow window_;
    ResourceManager<sf::Font> fonts_;
    ResourceManager<sf::Texture> textures_;
    AudioManager audio_;
    SaveManager saves_;
    Settings settings_;
    ShipClass selectedShip_{ShipClass::Fighter};
    std::unique_ptr<Renderer> renderer_;
    std::vector<std::unique_ptr<GameState>> states_;
    std::vector<Pending> pending_;
    std::string notice_;
    float fps_{0.f};
};
