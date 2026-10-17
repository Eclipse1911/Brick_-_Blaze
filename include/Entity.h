#pragma once

#include "Common.h"
#include "Camera.h"
#include "AssetManager.h"

enum class Direction {
    Left,
    Right
};

class Entity {
public:
    Entity(float x, float y, float w, float h)
        : m_x(x), m_y(y), m_width(w), m_height(h) {}
    virtual ~Entity() = default;

    virtual void update(float dt) = 0;
    virtual void render(SDL_Renderer* renderer, const Camera& camera, AssetManager& assets) = 0;

    RectF getBoundingBox() const {
        return RectF{ m_x, m_y, m_width, m_height };
    }

    float getX() const { return m_x; }
    float getY() const { return m_y; }
    void setPosition(float x, float y) { m_x = x; m_y = y; }

    float getVX() const { return m_vx; }
    float getVY() const { return m_vy; }
    void setVelocity(float vx, float vy) { m_vx = vx; m_vy = vy; }

    bool isAlive() const { return m_alive; }
    void setAlive(bool alive) { m_alive = alive; }

    Direction getFacing() const { return m_facing; }
    void setFacing(Direction dir) { m_facing = dir; }

protected:
    float m_x{0.0f};
    float m_y{0.0f};
    float m_width{0.0f};
    float m_height{0.0f};
    float m_vx{0.0f};
    float m_vy{0.0f};
    Direction m_facing{Direction::Right};
    bool m_alive{true};
};
