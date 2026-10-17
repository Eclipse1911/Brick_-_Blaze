#if __has_include("../include/NPC.h")
#include "../include/NPC.h"
#else
#include "NPC.h"
#endif
#include <cmath>

NPC::NPC(float x, float y, const NPCData& data)
    : Entity(x, y, 32.0f, 32.0f), m_data(data) {}

void NPC::update(float dt) {
    m_animTimer += dt;
}

bool NPC::isPlayerNearby(const RectF& playerBox) const {
    // Proximity interaction radius (approx 48 pixels horizontally, 36 vertically)
    RectF talkZone{ m_x - 32.0f, m_y - 20.0f, m_width + 64.0f, m_height + 40.0f };
    return talkZone.intersects(playerBox);
}

const std::vector<DialogueLine>& NPC::getCurrentDialogueLines() const {
    if (m_data.questState == QuestState::Completed) {
        return m_data.completedLines;
    } else if (m_data.questState == QuestState::InProgress) {
        return m_data.inProgressLines;
    }
    return m_data.introLines;
}

void NPC::render(SDL_Renderer* renderer, const Camera& camera, AssetManager& assets) {
    RectF box{ m_x, m_y, 32.0f, 32.0f };
    if (!camera.isVisible(box)) return;

    SDL_Rect dstRect = camera.worldToScreen(box);
    SDL_Texture* tex = assets.getTexture("npc_idle");
    if (tex) {
        SDL_RenderCopy(renderer, tex, nullptr, &dstRect);
    }

    // Floating prompt above NPC head if player is nearby
    // (Caller can set or we check player in game loop)
    // Draw animated name plate or prompt
    float bob = std::sin(m_animTimer * 5.0f) * 2.0f;
    SDL_Point screenPt = camera.worldToScreen(m_x - 12.0f, m_y - 20.0f + bob);

    assets.renderText("[E] Talk", screenPt.x, screenPt.y, SDL_Color{255, 235, 70, 255}, 1);
}
