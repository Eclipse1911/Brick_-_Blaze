#pragma once

#include "Entity.h"
#include "Level.h"
#include <algorithm>
#include <cstdint>

enum class PlayerState {
    Idle,
    Running,
    Jumping,
    Falling,
    Flying,
    Dying
};

class Player : public Entity {
public:
    Player(float x, float y);

    void handleInput(const Uint8* keyState, bool jumpPressed, bool jumpReleased);
    void update(float dt) override;
    void updatePhysicsAndCollisions(float dt, Level& level);
    void render(SDL_Renderer* renderer, const Camera& camera, AssetManager& assets) override;

    void resetToSpawn(float x, float y);
    void kill();

    // Jetpack & stats
    float getFuel() const { return m_fuel; }
    void addFuel(float amount) { m_fuel = clampVal(m_fuel + amount, 0.0f, JETPACK_MAX_FUEL); }
    bool hasJetpack() const { return m_fuel > 0.0f; }

    bool isGrounded() const { return m_isGrounded; }
    bool isDying() const { return m_state == PlayerState::Dying; }
    bool isDeadFinished() const { return m_deathTimer >= 1.2f; }

    int getGemsCollected() const { return m_gemsCollected; }
    void addGems(int count) { m_gemsCollected += count; }
    void deductGems(int count) { m_gemsCollected = std::max(0, m_gemsCollected - count); }

    bool hasTrophy() const { return m_hasTrophy; }
    void setHasTrophy(bool has) { m_hasTrophy = has; }

private:
    void resolveCollisionX(Level& level);
    void resolveCollisionY(Level& level);
    void checkHazardAndItemCollisions(Level& level);

    PlayerState m_state{PlayerState::Idle};
    bool m_isGrounded{false};
    bool m_wantsJump{false};
    bool m_wantsJetpack{false};
    float m_moveDir{0.0f};

    // Double-jump: 2 jumps allowed (1st = normal, 2nd = high boost)
    int m_jumpsRemaining{2};
    float m_lastMoveDir{0.0f}; // Remember last horizontal direction for air momentum

    float m_fuel{0.0f};
    bool m_hasTrophy{false};
    int m_gemsCollected{0};

    // Animation timers
    float m_animTimer{0.0f};
    int m_currentFrame{0};
    float m_deathTimer{0.0f};
};
