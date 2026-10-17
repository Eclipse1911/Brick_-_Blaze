#pragma once

#include "Entity.h"
#include "Level.h"

class Enemy : public Entity {
public:
    Enemy(float x, float y, float patrolDistance = 160.0f);

    void update(float dt) override;
    void updatePatrol(float dt, const Level& level);
    void render(SDL_Renderer* renderer, const Camera& camera, AssetManager& assets) override;

    bool checkPlayerCollision(const RectF& playerBox) const;

private:
    float m_startX{0.0f};
    float m_patrolDistance{160.0f};
    float m_speed{60.0f};
    float m_animTimer{0.0f};
};
