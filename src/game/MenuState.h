// MenuState.h - title screen with Main, High Scores and Settings pages.
#pragma once
#include <vector>
#include "../save/HighScoreEntry.h"
#include "Game.h"
#include "MenuList.h"

class MenuState : public GameState {
public:
    explicit MenuState(Game& g);
    void handleEvent(const sf::Event& ev) override;
    void update(float dt) override;
    void draw() override;

private:
    enum class Page { Main, Scores, Settings };
    void showPage(Page p);
    Page page_{Page::Main};
    MenuList menu_;
    std::vector<HighScoreEntry> scores_;
};
