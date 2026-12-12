#include "UpgradeState.h"
#include "../core/Config.h"

namespace {
const Color kWhite{255, 255, 255, 255}, kGold{255, 215, 80, 255}, kGrey{170, 175, 190, 255};
const float kCx = Config::kWidth / 2.f;
}

UpgradeState::UpgradeState(Game& g, World& world)
    : GameState(g), world_(world), menu_(std::vector<std::string>{}, kCx, 300.f, 50.f) {
    refresh();
}

void UpgradeState::refresh() {
    std::vector<std::string> items;
    for (const Upgrade& u : world_.player().upgrades())
        items.push_back(u.name() + "    Lv " + std::to_string(u.level()) + "/" + std::to_string(u.maxLevel()) + "    " +
                        (u.maxed() ? std::string("MAX") : "cost " + std::to_string(u.cost())));
    items.push_back("Continue to Wave " + std::to_string(world_.wave() + 1));
    menu_.setItems(std::move(items));
}

void UpgradeState::handleEvent(const sf::Event& ev) {
    MenuAction a = menu_.handleEvent(ev, game_.audio());
    if (a.index < 0 || a.dir != 0) return;
    const auto& ups = world_.player().upgrades();
    if (a.index < static_cast<int>(ups.size())) {
        const std::string name = ups[a.index].name();
        bool maxed = ups[a.index].maxed();
        if (world_.player().buyUpgrade(static_cast<std::size_t>(a.index))) {
            message_ = "Installed: " + name;
            game_.audio().play(SoundId::UpgradeBuy);
        } else {
            message_ = maxed ? name + " is already at maximum" : "Not enough salvage";
        }
        refresh();
    } else {
        world_.beginNextWave();   // phase returns to Playing before we pop
        game_.pop();
    }
}

void UpgradeState::update(float dt) { game_.renderer().updateStars(dt); }

void UpgradeState::draw() {
    Renderer& r = game_.renderer();
    r.drawBackground();
    r.drawText("WAVE " + std::to_string(world_.wave()) + " COMPLETE", kCx, 90.f, 56, Color{120, 255, 160, 255});
    r.drawText("Salvage: " + std::to_string(world_.player().inventory().salvage()) + "     Score: " +
               std::to_string(world_.score().value()), kCx, 160.f, 26, kGold);
    r.drawText("Spend salvage on upgrades. Hull is repaired by 25% between waves.", kCx, 205.f, 18, kGrey);
    menu_.draw(r);
    const auto& ups = world_.player().upgrades();
    if (menu_.selected() < static_cast<int>(ups.size()))
        r.drawText(ups[menu_.selected()].description(), kCx, 580.f, 22, Color{120, 220, 255, 255});
    if (!message_.empty()) r.drawText(message_, kCx, 630.f, 22, kWhite);
}
