#if __has_include("../include/HUD.h")
#include "../include/HUD.h"
#else
#include "HUD.h"
#endif
#include <iomanip>
#include <sstream>

HUD::HUD() {}

void HUD::render(SDL_Renderer* renderer, AssetManager& assets, int score, int lives, int levelNumber, float fuel, bool hasTrophy, int gems) {
    // Simple flat dark bar at top
    SDL_Rect barRect{ 0, 0, SCREEN_WIDTH, 36 };
    SDL_SetRenderDrawColor(renderer, 20, 20, 30, 255);
    SDL_RenderFillRect(renderer, &barRect);

    // Gold separator line
    SDL_SetRenderDrawColor(renderer, 200, 160, 30, 255);
    SDL_RenderDrawLine(renderer, 0, 35, SCREEN_WIDTH, 35);

    // Score
    std::ostringstream ss;
    ss << "SCORE:" << std::setw(5) << std::setfill('0') << score;
    assets.renderText(ss.str(), 12, 10, SDL_Color{255, 255, 255, 255}, 2);

    // Level
    assets.renderText("LVL:" + std::to_string(levelNumber), 220, 10, SDL_Color{100, 200, 255, 255}, 2);

    // Lives
    assets.renderText("LIVES:" + std::to_string(std::max(0, lives)), 340, 10, SDL_Color{255, 90, 90, 255}, 2);

    // Gems
    assets.renderText("GEMS:" + std::to_string(gems), 490, 10, SDL_Color{80, 230, 130, 255}, 2);

    // Trophy / Door hint (right side)
    if (hasTrophy) {
        Uint32 t = SDL_GetTicks();
        if ((t / 500) % 2 == 0) {
            assets.renderText("-> FIND THE DOOR!", 620, 10, SDL_Color{255, 230, 40, 255}, 2);
        }
    } else {
        assets.renderText("FIND THE TROPHY!", 620, 10, SDL_Color{160, 160, 180, 255}, 2);
    }
}
