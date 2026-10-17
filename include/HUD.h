#pragma once

#include "Common.h"
#include "AssetManager.h"
#include <string>

class HUD {
public:
    HUD();

    void render(SDL_Renderer* renderer, AssetManager& assets, int score, int lives, int levelNumber, float fuel, bool hasTrophy, int gems);

private:
    float m_flashTimer{0.0f};
};
