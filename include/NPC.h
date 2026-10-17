#pragma once

#include "Entity.h"
#include "DialogueSystem.h"

class NPC : public Entity {
public:
    NPC(float x, float y, const NPCData& data);

    void update(float dt) override;
    void render(SDL_Renderer* renderer, const Camera& camera, AssetManager& assets) override;

    bool isPlayerNearby(const RectF& playerBox) const;
    const std::vector<DialogueLine>& getCurrentDialogueLines() const;

    NPCData& getData() { return m_data; }
    const NPCData& getData() const { return m_data; }

private:
    NPCData m_data;
    float m_animTimer{0.0f};
    bool m_playerNear{false};
};
