#include "MenuState.h"
#include "../core/Config.h"
#include "../core/SaveFileException.h"
#include "PlayState.h"

namespace {
const Color kWhite{255, 255, 255, 255}, kGold{255, 215, 80, 255}, kGrey{170, 175, 190, 255};
const float kCx = Config::kWidth / 2.f;
}

// Constructor starts menu music and builds the main menu page.
MenuState::MenuState(Game& g) : GameState(g) {
    game_.audio().playMusic(AudioManager::Track::Menu);
    showPage(Page::Main);
}

// Builds the option list for the requested page; a lambda converts boolean settings into On/Off text.
void MenuState::showPage(Page p) {
    page_ = p;
    menu_.setSelected(0);
// Lambda: a small local function used only here to convert a bool into readable menu text.
    auto onOff = [](bool b) { return b ? "On" : "Off"; };
    switch (p) {
        case Page::Main:
            menu_ = MenuList({"Campaign", "Endless", std::string("Ship:   <  ") + shipClassInfo(game_.selectedShip()).name + "  >",
                              "High Scores", "Settings", "Quit"}, kCx, 290.f, 52.f);
            break;
        case Page::Settings:
            menu_ = MenuList({std::string("Difficulty:   <  ") + toString(static_cast<Difficulty>(game_.settings().difficulty)) + "  >",
                              std::string("Show FPS:   ") + onOff(game_.settings().showFps),
                              std::string("Sound effects:   ") + onOff(game_.settings().sound),
                              std::string("Music:   ") + onOff(game_.settings().music), "Back"}, kCx, 300.f, 54.f);
            break;
        case Page::Scores:
            break;
    }
}

// Routes input according to the current page and updates settings, scores, ship choice, or game state.
void MenuState::handleEvent(const sf::Event& ev) {
    if (page_ == Page::Scores) {
        if (ev.type == sf::Event::KeyPressed || ev.type == sf::Event::MouseButtonPressed) showPage(Page::Main);
        return;
    }
    if (ev.type == sf::Event::KeyPressed && ev.key.code == sf::Keyboard::Escape) {
        if (page_ == Page::Main) game_.quit(); else showPage(Page::Main);
        return;
    }
    MenuAction a = menu_.handleEvent(ev, game_.audio());
    if (a.index < 0) return;
    int step = (a.dir == 0) ? 1 : a.dir;

    if (page_ == Page::Main) {
        switch (a.index) {
// Creates a PlayState with unique ownership; Game receives the pointer and manages its lifetime.
            case 0: game_.change(std::make_unique<PlayState>(game_, game_.selectedShip(), GameMode::Campaign)); break;
            case 1: game_.change(std::make_unique<PlayState>(game_, game_.selectedShip(), GameMode::Endless)); break;
            case 2: {
                game_.selectedShip() = nextShipClass(game_.selectedShip(), step);
                int keep = menu_.selected();
                showPage(Page::Main);
                menu_.setSelected(keep);
                break;
            }
            case 3:
                try { scores_ = game_.saves().loadScores(); } catch (const SaveFileException&) { scores_.clear(); }
                page_ = Page::Scores;
                break;
            case 4: showPage(Page::Settings); break;
            case 5: game_.quit(); break;
        }
    } else if (page_ == Page::Settings) {
        Settings& s = game_.settings();
        switch (a.index) {
            case 0: s.difficulty = (s.difficulty + step + 3) % 3; break;
            case 1: s.showFps = !s.showFps; break;
            case 2: s.sound = !s.sound; game_.audio().setSoundEnabled(s.sound); break;
            case 3: s.music = !s.music; game_.audio().setMusicEnabled(s.music); break;
            default: showPage(Page::Main); return;
        }
        try { game_.saves().saveSettings(s); } catch (const SaveFileException&) {}
        int keep = menu_.selected();
        showPage(Page::Settings);
        menu_.setSelected(keep);
    }
}

// Advances background stars while the menu is visible.
void MenuState::update(float dt) { game_.renderer().updateStars(dt); }

// Draws the title and whichever page is active (main menu, high scores, or settings).
void MenuState::draw() {
    Renderer& r = game_.renderer();
    r.drawBackground();
    r.drawText("ORBITAL SIEGE", kCx, 120.f, 78, Color{120, 210, 255, 255});
    r.drawText("Defend the station. Survive the waves.", kCx, 185.f, 22, kGrey);

    if (page_ == Page::Scores) {
        r.drawText("HIGH SCORES", kCx, 250.f, 36, kGold);
        if (scores_.empty()) r.drawText("No scores yet - go fly!", kCx, 340.f, 26, kGrey);
        for (std::size_t i = 0; i < scores_.size(); ++i)
            r.drawText(std::to_string(i + 1) + ".   " + std::to_string(scores_[i].score) + "      " + scores_[i].mode + "  -  " +
                       scores_[i].ship, kCx, 300.f + i * 34.f, 24, i == 0 ? kGold : kWhite);
        r.drawText("Press any key to go back", kCx, Config::kHeight - 40.f, 18, kGrey);
        return;
    }
    menu_.draw(r);
    if (page_ == Page::Main) {
        ShipClassInfo info = shipClassInfo(game_.selectedShip());
        r.drawText(std::string("Speed ") + std::to_string(static_cast<int>(info.stats.speed)) + "   |   Hull " +
                   std::to_string(info.stats.maxHealth), kCx, 630.f, 20, kWhite);
        r.drawText(info.special, kCx, 658.f, 18, Color{120, 220, 255, 255});
        r.drawText("W/A/S/D or arrows: move   Space: fire   Shift: special   1-3: weapons   Esc: pause", kCx, 700.f, 15, kGrey);
    } else {
        r.drawText("Esc: back", kCx, Config::kHeight - 40.f, 18, kGrey);
    }
    if (!game_.notice().empty()) r.drawText(game_.notice(), kCx, 245.f, 15, Color{255, 120, 100, 255});
}
