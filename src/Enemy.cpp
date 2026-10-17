#if __has_include("../include/Enemy.h")
#include "../include/Enemy.h"
#else
#include "Enemy.h"
#endif
#include <cmath>

Enemy::Enemy(float x, float y, float patrolDistance)
    : Entity(x, y, 26.0f, 26.0f), m_startX(x), m_patrolDistance(patrolDistance)
{
    m_facing = Direction::Left;
    m_vx = -m_speed;
}

void Enemy::update(float dt) {
    m_animTimer += dt;
}

void Enemy::updatePatrol(float dt, const Level& level) {
    m_animTimer += dt;

    float nextX = m_x + m_vx * dt;

    // Check distance limits
    if (m_vx > 0.0f && nextX > m_startX + m_patrolDistance) {
        m_vx = -m_speed;
        m_facing = Direction::Left;
    } else if (m_vx < 0.0f && nextX < m_startX - m_patrolDistance) {
        m_vx = m_speed;
        m_facing = Direction::Right;
    }

    // Check wall collisions in level
    int checkTileX = static_cast<int>((m_vx > 0.0f) ? (nextX + m_width) : nextX) / TILE_SIZE;
    int checkTileY = static_cast<int>(m_y + m_height / 2.0f) / TILE_SIZE;

    if (level.isSolidTile(checkTileX, checkTileY)) {
        // Reverse direction
        m_vx = -m_vx;
        m_facing = (m_vx > 0.0f) ? Direction::Right : Direction::Left;
    } else {
        m_x = nextX;
    }

    // Check ledge edge (don't walk off cliffs unless intended)
    int floorTileX = static_cast<int>((m_vx > 0.0f) ? (m_x + m_width + 2.0f) : (m_x - 2.0f)) / TILE_SIZE;
    int floorTileY = static_cast<int>(m_y + m_height + 4.0f) / TILE_SIZE;
    if (!level.isSolidTile(floorTileX, floorTileY)) {
        m_vx = -m_vx;
        m_facing = (m_vx > 0.0f) ? Direction::Right : Direction::Left;
    }
}

bool Enemy::checkPlayerCollision(const RectF& playerBox) const {
    // Generous hitbox for enemy collision
    RectF enemyBox{ m_x + 3.0f, m_y + 3.0f, m_width - 6.0f, m_height - 6.0f };
    return enemyBox.intersects(playerBox);
}

void Enemy::render(SDL_Renderer* renderer, const Camera& camera, AssetManager& assets) {
    RectF box{ m_x, m_y, 32.0f, 32.0f };
    if (!camera.isVisible(box)) return;

    SDL_Rect dstRect = camera.worldToScreen(box);
    SDL_Texture* tex = assets.getTexture("enemy_idle");
    if (!tex) return;

    SDL_RendererFlip flip = (m_facing == Direction::Left) ? SDL_FLIP_NONE : SDL_FLIP_HORIZONTAL;
    SDL_RenderCopyEx(renderer, tex, nullptr, &dstRect, 0.0, nullptr, flip);
}
