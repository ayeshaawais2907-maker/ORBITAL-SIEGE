// UpgradeState.h - between-wave screen where salvage is spent on ship upgrades.
#pragma once
#include <string>
#include "../world/World.h"
#include "Game.h"
#include "MenuList.h"

// Inheritance: this screen implements the abstract GameState contract.
class UpgradeState : public GameState {
public:
    UpgradeState(Game& g, World& world);
    void handleEvent(const sf::Event& ev) override;
    void update(float dt) override;
    void draw() override;

private:
    void refresh();
// Non-owning association/reference: PlayState owns World, while UpgradeState temporarily uses it.
    World& world_;   // association: PlayState (below us on the stack) owns the world
// Composition: UpgradeState owns the menu widget it displays.
    MenuList menu_;
    std::string message_;
};
