#include <iostream>
#include "game/Game.h"
#include "core/ResourceLoadException.h"

// Program entry point: constructs the Game object and starts its main loop.
int main() {
    try {
// Automatic object lifetime: game is destroyed when main exits (RAII).
        Game game;
// Transfers control to the application's event/update/render loop.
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
