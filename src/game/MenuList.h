// MenuList.h - small reusable keyboard + mouse menu widget.
#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "../audio/AudioManager.h"
#include "../graphics/Renderer.h"

// Small data structure returned by handleEvent; groups the selected index and left/right/activate direction.
struct MenuAction {
    int index{-1};   // -1 = nothing happened
    int dir{0};      // 0 = activated, -1/+1 = left/right pressed
};

// Reusable menu component; its private data is hidden and accessed through public methods (encapsulation).
class MenuList {
public:
    MenuList() = default;
    MenuList(std::vector<std::string> items, float centerX, float startY, float spacing);

    void setItems(std::vector<std::string> items);
    void setSelected(int i) { sel_ = i; }
    int selected() const { return sel_; }
    MenuAction handleEvent(const sf::Event& ev, AudioManager& audio);
    void draw(Renderer& r) const;

private:
    int hit(float mx, float my) const;
// Dynamic list of labels; vector manages its own memory.
    std::vector<std::string> items_;
    int sel_{0};
    float cx_{500.f}, y0_{300.f}, gap_{50.f};
};
