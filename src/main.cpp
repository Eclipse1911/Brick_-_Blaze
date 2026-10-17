#define SDL_MAIN_HANDLED
#if __has_include("../include/Game.h")
#include "../include/Game.h"
#else
#include "Game.h"
#endif
#include <iostream>

int main(int argc, char* argv[]) {
    // Suppress unused parameter warnings
    (void)argc;
    (void)argv;

    std::cout << "====================================================\n";
    std::cout << " Dangerous Relics: The Lost Catacombs (C++17 / SDL2)\n";
    std::cout << " Inspired by the classic 1990 MS-DOS 'Dangerous Dave'\n";
    std::cout << "====================================================\n";

    Game game;
    if (!game.init()) {
        std::cerr << "[Error] Failed to initialize game engine.\n";
        return 1;
    }

    game.run();

    std::cout << "[Shutdown] Game exited cleanly.\n";
    return 0;
}
