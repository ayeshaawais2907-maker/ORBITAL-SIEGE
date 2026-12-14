// Renderer.h - the only class that turns game objects into SFML draw calls.
#pragma once
#include <SFML/Graphics.hpp>
#include <unordered_map>
#include <vector>
#include "../core/ResourceManager.h"
#include "../world/World.h"

// Renderer separates presentation from game rules (separation of concerns).
class Renderer {
public:
    enum class Align { Left, Center, Right };

    Renderer(sf::RenderWindow& window, const sf::Font& font, const ResourceManager<sf::Texture>& textures);

    // effects (parallax star field, explosion and engine particles)
    void updateStars(float dt);
    void updateEffects(const World& world, float dt, const std::vector<Explosion>& explosions);

    void drawBackground();
    void drawWorld(const World& world);
    void drawHud(const World& world, bool showFps, float fps);

    // y is the vertical centre of the text
    void drawText(const std::string& s, float x, float y, unsigned size, Color c = Color{},
                  Align a = Align::Center);
    void drawRect(float x, float y, float w, float h, Color fill, Color outline = Color{0, 0, 0, 0});
    void dim(unsigned char alpha);

private:
    struct Star { float x, y, speed, size; unsigned char bright; };
    struct Particle { Vec2 pos, vel; float life, maxLife, size; Color color; };

    void drawShape(const RenderInfo& r, Vec2 pos);
    const sf::Texture* findSprite(const char* id);   // nullptr if that sprite was not loaded
    static sf::Color toSf(Color c) { return sf::Color(c.r, c.g, c.b, c.a); }

// Non-owning reference association: the Game owns the window; Renderer draws into it.
    sf::RenderWindow& window_;
    const sf::Font& font_;
// Non-owning const reference: Renderer reads textures but does not own or modify the manager.
    const ResourceManager<sf::Texture>& textures_;
// Cache maps sprite names to texture pointers for faster repeated lookups.
    std::unordered_map<const char*, const sf::Texture*> spriteCache_;
    std::vector<Star> stars_;
    std::vector<Particle> particles_;
};
