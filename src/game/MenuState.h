// MenuState.h - title screen with Main, High Scores and Settings pages.
#pragma once
#include <vector>
#include "../save/HighScoreEntry.h"
#include "Game.h"
#include "MenuList.h"

// Inheritance: MenuState is one concrete implementation of the abstract GameState screen interface.
class MenuState : public GameState {
public:
    explicit MenuState(Game& g);
    void handleEvent(const sf::Event& ev) override;
    void update(float dt) override;
    void draw() override;

private:
// Scoped enum records which menu page is active.
    enum class Page { Main, Scores, Settings };
    void showPage(Page p);
    Page page_{Page::Main};
// Composition: the menu screen owns a reusable MenuList object.
    MenuList menu_;
// Stores the loaded high-score records in a dynamic container.
    std::vector<HighScoreEntry> scores_;
};
