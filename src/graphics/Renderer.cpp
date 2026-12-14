// Renderer.cpp - all SFML drawing: sprites (with shape fallback), HUD, star field, particles.
#include "Renderer.h"
#include <algorithm>
#include <cmath>
#include "../core/Config.h"
#include "../core/Random.h"

// Stores references to the window/font/texture manager and creates the star layers.
Renderer::Renderer(sf::RenderWindow& window, const sf::Font& font, const ResourceManager<sf::Texture>& textures)
    : window_(window), font_(font), textures_(textures) {
    // three parallax layers: far (slow, dim) to near (fast, bright)
    const float speeds[3] = {18.f, 50.f, 120.f};
    const float sizes[3] = {1.f, 1.6f, 2.4f};
    const unsigned char bright[3] = {90, 160, 235};
    const int counts[3] = {70, 50, 30};
    for (int layer = 0; layer < 3; ++layer)
        for (int i = 0; i < counts[layer]; ++i)
            stars_.push_back({randRange(0.f, Config::kWidth), randRange(0.f, Config::kHeight), speeds[layer],
                              sizes[layer], bright[layer]});
}

// Moves stars according to delta time; stars that leave the screen are repositioned at the top.
void Renderer::updateStars(float dt) {
    for (auto& s : stars_) {
        s.y += s.speed * dt;
        if (s.y > Config::kHeight) { s.y = 0.f; s.x = randRange(0.f, Config::kWidth); }
    }
}

// Creates and updates explosion particles and the player's engine trail; removes expired particles.
void Renderer::updateEffects(const World& world, float dt, const std::vector<Explosion>& explosions) {
    updateStars(dt);
    for (const auto& ex : explosions) {
        int n = std::min(40, 12 + static_cast<int>(ex.size / 3.f));
        for (int i = 0; i < n; ++i) {
            float ang = randRange(0.f, 2.f * Config::kPi), spd = randRange(60.f, 120.f + ex.size * 3.f);
            float life = randRange(0.35f, 0.9f);
            Color c = (i % 3 == 0) ? Color{255, 240, 180, 255} : ex.color;
            particles_.push_back({ex.pos, Vec2{std::cos(ang), std::sin(ang)} * spd, life, life, randRange(2.f, 4.5f), c});
        }
    }
    // engine trail behind the player ship
    const PlayerShip& p = world.player();
    if (world.phase() == Phase::Playing)
        particles_.push_back({p.position() + Vec2{randRange(-5.f, 5.f), 18.f}, Vec2{randRange(-15.f, 15.f), randRange(120.f, 200.f)},
                              0.3f, 0.3f, 2.5f, Color{255, 160, 60, 255}});
    for (auto& pt : particles_) { pt.pos += pt.vel * dt; pt.life -= dt; }
    particles_.erase(std::remove_if(particles_.begin(), particles_.end(), [](const Particle& pt) { return pt.life <= 0.f; }),
                     particles_.end());
    if (particles_.size() > 1500) particles_.erase(particles_.begin(), particles_.begin() + (particles_.size() - 1500));
}

// Draws every star in the background using SFML shapes.
void Renderer::drawBackground() {
    sf::RectangleShape dot;
    for (const auto& s : stars_) {
        dot.setSize({s.size, s.size});
        dot.setPosition(s.x, s.y);
        dot.setFillColor(sf::Color(s.bright, s.bright, static_cast<sf::Uint8>(std::min(255, s.bright + 20)), 255));
        window_.draw(dot);
    }
}

// Looks up a texture and caches the pointer so repeated sprite IDs do not require repeated map searches.
const sf::Texture* Renderer::findSprite(const char* id) {
    auto it = spriteCache_.find(id);
    if (it != spriteCache_.end()) return it->second;
    const sf::Texture* tex = textures_.has(id) ? &textures_.get(id) : nullptr;
    spriteCache_[id] = tex;
    return tex;
}

// Draws a sprite when available; otherwise switches to a simple geometric fallback shape.
void Renderer::drawShape(const RenderInfo& r, Vec2 pos) {
    sf::Color col = toSf(r.color);
    bool spriteDrawn = false;
    const sf::Texture* spriteTex = r.sprite ? findSprite(r.sprite) : nullptr;
    if (spriteTex) {   // real artwork, scaled to spriteSize
        const sf::Texture& tex = *spriteTex;
        sf::Sprite sp(tex);
        sf::Vector2u ts = tex.getSize();
        float scale = r.spriteSize / static_cast<float>(std::max(ts.x, ts.y));
        sp.setOrigin(ts.x / 2.f, ts.y / 2.f);
        sp.setScale(scale, scale);
        sp.setPosition(pos.x, pos.y);
        sp.setRotation(r.rotation);
        if (r.flash) sp.setColor(sf::Color(255, 120, 120));
        window_.draw(sp);
        spriteDrawn = true;
    }
    if (!spriteDrawn) switch (r.shape) {
        case ShapeKind::Triangle: {
            sf::ConvexShape s(3);
            s.setPoint(0, {0.f, -r.h / 2.f}); s.setPoint(1, {r.w / 2.f, r.h / 2.f}); s.setPoint(2, {-r.w / 2.f, r.h / 2.f});
            s.setFillColor(col); s.setPosition(pos.x, pos.y); s.setRotation(r.rotation);
            window_.draw(s);
            break;
        }
        case ShapeKind::Diamond: {
            sf::ConvexShape s(4);
            s.setPoint(0, {0.f, -r.h / 2.f}); s.setPoint(1, {r.w / 2.f, 0.f});
            s.setPoint(2, {0.f, r.h / 2.f}); s.setPoint(3, {-r.w / 2.f, 0.f});
            s.setFillColor(col); s.setOutlineThickness(2.f); s.setOutlineColor(sf::Color(255, 255, 255, 70));
            s.setPosition(pos.x, pos.y); s.setRotation(r.rotation);
            window_.draw(s);
            break;
        }
        case ShapeKind::Rect: {
            sf::RectangleShape s({r.w, r.h});
            s.setOrigin(r.w / 2.f, r.h / 2.f); s.setFillColor(col); s.setPosition(pos.x, pos.y); s.setRotation(r.rotation);
            window_.draw(s);
            break;
        }
        case ShapeKind::Circle:
        case ShapeKind::Rock: {
            sf::CircleShape s(r.w, r.shape == ShapeKind::Rock ? 7 : 24);
            s.setOrigin(r.w, r.w); s.setFillColor(col); s.setPosition(pos.x, pos.y); s.setRotation(r.rotation);
            if (r.shape == ShapeKind::Rock) { s.setOutlineThickness(2.f); s.setOutlineColor(sf::Color(70, 65, 60)); }
            window_.draw(s);
            break;
        }
        case ShapeKind::Well: {
            for (int i = 0; i < 3; ++i) {
                float rad = r.w * (1.f - i * 0.33f);
                sf::CircleShape s(rad, 48);
                s.setOrigin(rad, rad); s.setPosition(pos.x, pos.y);
                s.setFillColor(sf::Color(r.color.r, r.color.g, r.color.b, static_cast<sf::Uint8>(14 + i * 10)));
                s.setOutlineThickness(1.5f); s.setOutlineColor(sf::Color(r.color.r, r.color.g, r.color.b, 90));
                window_.draw(s);
            }
            break;
        }
    }
    if (r.glow) {
        float rad = std::max(std::max(r.w, r.h), r.spriteSize * 0.75f) * 0.75f + 4.f;
        sf::CircleShape ring(rad, 32);
        ring.setOrigin(rad, rad); ring.setPosition(pos.x, pos.y);
        ring.setFillColor(sf::Color::Transparent); ring.setOutlineThickness(2.f);
        ring.setOutlineColor(sf::Color(160, 220, 255, 210));
        window_.draw(ring);
    }
    if (r.hpFraction >= 0.f) {
        float extent = std::max(r.h, r.sprite ? r.spriteSize : 0.f);
        float bw = std::max(r.w, 30.f), y = pos.y - extent / 2.f - 10.f;
        drawRect(pos.x - bw / 2.f, y, bw, 5.f, Color{40, 0, 0, 200});
        drawRect(pos.x - bw / 2.f, y, bw * r.hpFraction, 5.f, Color{230, 60, 60, 255});
    }
}

void Renderer::drawWorld(const World& world) {
    for (const auto& e : world.entities())                       // hazards first, so they sit behind ships
        if (e->renderInfo().shape == ShapeKind::Well) drawShape(e->renderInfo(), e->position());
    for (const auto& e : world.entities()) {                     // single polymorphic loop
        RenderInfo r = e->renderInfo();
        if (r.shape != ShapeKind::Well) drawShape(r, e->position());
    }
    for (const Projectile* p : world.projectiles()) drawShape(p->renderInfo(), p->position());

    sf::RectangleShape dot;
    for (const auto& pt : particles_) {
        float k = pt.life / pt.maxLife;
        dot.setSize({pt.size, pt.size});
        dot.setPosition(pt.pos.x, pt.pos.y);
        dot.setFillColor(sf::Color(pt.color.r, pt.color.g, pt.color.b, static_cast<sf::Uint8>(255 * k)));
        window_.draw(dot);
    }
    drawShape(world.player().renderInfo(), world.player().position());
}

void Renderer::drawText(const std::string& s, float x, float y, unsigned size, Color c, Align a) {
    sf::Text t(s, font_, size);
    t.setFillColor(toSf(c));
    sf::FloatRect b = t.getLocalBounds();
    float ox = (a == Align::Left) ? b.left : (a == Align::Center ? b.left + b.width / 2.f : b.left + b.width);
    t.setOrigin(ox, b.top + b.height / 2.f);
    t.setPosition(x, y);
    window_.draw(t);
}

void Renderer::drawRect(float x, float y, float w, float h, Color fill, Color outline) {
    sf::RectangleShape r({w, h});
    r.setPosition(x, y);
    r.setFillColor(toSf(fill));
    if (outline.a > 0) { r.setOutlineThickness(1.5f); r.setOutlineColor(toSf(outline)); }
    window_.draw(r);
}

void Renderer::dim(unsigned char alpha) { drawRect(0.f, 0.f, Config::kWidth, Config::kHeight, Color{0, 0, 10, alpha}); }

void Renderer::drawHud(const World& w, bool showFps, float fps) {
    const PlayerShip& p = w.player();
    const float W = Config::kWidth, H = Config::kHeight;
    drawText("SCORE  " + std::to_string(w.score().value()), 20.f, 24.f, 24, Color{255, 255, 255, 255}, Align::Left);
    std::string waveStr = "WAVE " + std::to_string(w.wave()) + (w.totalWaves() > 0 ? " / " + std::to_string(w.totalWaves()) : " (Endless)");
    drawText(waveStr, 20.f, 52.f, 18, Color{150, 200, 255, 255}, Align::Left);
    drawText("SALVAGE  " + std::to_string(p.inventory().salvage()), W - 20.f, 24.f, 22, Color{255, 200, 70, 255}, Align::Right);
    if (showFps) drawText(std::to_string(static_cast<int>(fps)) + " FPS", W / 2.f, 16.f, 14, Color{140, 140, 140, 255});

    // hull bar
    drawRect(20.f, H - 34.f, 240.f, 16.f, Color{30, 30, 40, 220}, Color{120, 120, 140, 255});
    float f = p.health().fraction();
    Color hc = f > 0.5f ? Color{80, 220, 110, 255} : (f > 0.25f ? Color{240, 200, 60, 255} : Color{240, 70, 60, 255});
    drawRect(20.f, H - 34.f, 240.f * f, 16.f, hc);
    drawText("HULL " + std::to_string(p.health().current()) + "/" + std::to_string(p.health().max()), 24.f, H - 50.f, 15,
             Color{220, 220, 230, 255}, Align::Left);

    // special ability bar
    drawRect(W - 260.f, H - 34.f, 240.f, 16.f, Color{30, 30, 40, 220}, Color{120, 120, 140, 255});
    drawRect(W - 260.f, H - 34.f, 240.f * p.specialCharge(), 16.f, p.specialReady() ? Color{120, 220, 255, 255} : Color{70, 110, 150, 255});
    drawText(p.specialReady() ? "SPECIAL [Shift] READY" : "SPECIAL charging", W - 20.f, H - 50.f, 15,
             Color{220, 220, 230, 255}, Align::Right);

    // weapon slots
    for (std::size_t i = 0; i < p.weaponCount(); ++i) {
        bool sel = i == p.currentIndex();
        drawText("[" + std::to_string(i + 1) + "] " + p.weaponAt(i).name(), W / 2.f - 150.f + 150.f * i, H - 26.f, 16,
                 sel ? Color{255, 230, 90, 255} : Color{140, 140, 150, 255});
    }

    if (w.banner() > 0.f) {
        unsigned char a = static_cast<unsigned char>(255.f * std::min(1.f, w.banner() / 0.8f));
        drawText(w.isBossWave() ? "BOSS WAVE " + std::to_string(w.wave()) : "WAVE " + std::to_string(w.wave()), W / 2.f,
                 H * 0.3f, 56, w.isBossWave() ? Color{255, 90, 90, a} : Color{255, 255, 255, a});
    }
}
