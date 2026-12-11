#include "MenuList.h"
#include <cmath>

namespace {
const Color kGold{255, 215, 80, 255}, kGrey{170, 175, 190, 255};
}

MenuList::MenuList(std::vector<std::string> items, float centerX, float startY, float spacing)
    : items_(std::move(items)), cx_(centerX), y0_(startY), gap_(spacing) {}

void MenuList::setItems(std::vector<std::string> items) {
    items_ = std::move(items);
    if (sel_ >= static_cast<int>(items_.size())) sel_ = 0;
}

int MenuList::hit(float mx, float my) const {
    for (std::size_t i = 0; i < items_.size(); ++i)
        if (std::abs(my - (y0_ + i * gap_)) < gap_ / 2.f && std::abs(mx - cx_) < 260.f) return static_cast<int>(i);
    return -1;
}

MenuAction MenuList::handleEvent(const sf::Event& ev, AudioManager& audio) {
    const int n = static_cast<int>(items_.size());
    if (n == 0) return {};
    if (ev.type == sf::Event::KeyPressed) {
        switch (ev.key.code) {
            case sf::Keyboard::Up: case sf::Keyboard::W: sel_ = (sel_ + n - 1) % n; audio.play(SoundId::MenuMove); break;
            case sf::Keyboard::Down: case sf::Keyboard::S: sel_ = (sel_ + 1) % n; audio.play(SoundId::MenuMove); break;
            case sf::Keyboard::Left: case sf::Keyboard::A: audio.play(SoundId::MenuSelect); return {sel_, -1};
            case sf::Keyboard::Right: case sf::Keyboard::D: audio.play(SoundId::MenuSelect); return {sel_, +1};
            case sf::Keyboard::Return: case sf::Keyboard::Space: audio.play(SoundId::MenuSelect); return {sel_, 0};
            default: break;
        }
    } else if (ev.type == sf::Event::MouseMoved) {
        int h = hit(static_cast<float>(ev.mouseMove.x), static_cast<float>(ev.mouseMove.y));
        if (h >= 0 && h != sel_) { sel_ = h; audio.play(SoundId::MenuMove); }
    } else if (ev.type == sf::Event::MouseButtonPressed && ev.mouseButton.button == sf::Mouse::Left) {
        int h = hit(static_cast<float>(ev.mouseButton.x), static_cast<float>(ev.mouseButton.y));
        if (h >= 0) { sel_ = h; audio.play(SoundId::MenuSelect); return {h, 0}; }
    }
    return {};
}

void MenuList::draw(Renderer& r) const {
    for (std::size_t i = 0; i < items_.size(); ++i) {
        bool sel = static_cast<int>(i) == sel_;
        r.drawText(items_[i], cx_, y0_ + i * gap_, sel ? 34 : 28, sel ? kGold : kGrey);
    }
}
