#include "MenuList.h"
#include <cmath>

namespace {
const Color kGold{255, 215, 80, 255}, kGrey{170, 175, 190, 255};
}

// Constructor moves the supplied menu labels into the object and stores layout values.
MenuList::MenuList(std::vector<std::string> items, float centerX, float startY, float spacing)
    : items_(std::move(items)), cx_(centerX), y0_(startY), gap_(spacing) {}

// Replaces the menu options and resets selection if the old index is now out of range.
void MenuList::setItems(std::vector<std::string> items) {
    items_ = std::move(items);
    if (sel_ >= static_cast<int>(items_.size())) sel_ = 0;
}

// Converts mouse coordinates into a menu-item index; -1 means no item was hit.
int MenuList::hit(float mx, float my) const {
    for (std::size_t i = 0; i < items_.size(); ++i)
        if (std::abs(my - (y0_ + i * gap_)) < gap_ / 2.f && std::abs(mx - cx_) < 260.f) return static_cast<int>(i);
    return -1;
}

// Converts keyboard/mouse input into a MenuAction instead of directly changing the game screen.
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

// Loops through menu labels and draws the selected item in a highlighted style.
void MenuList::draw(Renderer& r) const {
    for (std::size_t i = 0; i < items_.size(); ++i) {
        bool sel = static_cast<int>(i) == sel_;
        r.drawText(items_[i], cx_, y0_ + i * gap_, sel ? 34 : 28, sel ? kGold : kGrey);
    }
}
