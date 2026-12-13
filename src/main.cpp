#include <iostream>
#include "game/Game.h"
#include "core/ResourceLoadException.h"

int main() {
    try {
        Game game;
        game.run();
    } catch (const ResourceLoadException& e) {
        std::cerr << "Failed to load a required resource: " << e.what() << "\n"
                  << "Place a TrueType font at assets/fonts/main.ttf next to the executable.\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 2;
    }
    return 0;
}
