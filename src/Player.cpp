#if __has_include("../include/Player.h")
#include "../include/Player.h"
#else
#include "Player.h"
#endif
#include <algorithm>
#include <cmath>
#include <iostream>

Player::Player(float x, float y)
    : Entity(x, y, 22.0f, 28.0f) // Player hitbox slightly smaller than 32x32 tile for responsive feel
{
    resetToSpawn(x, y);
}

void Player::resetToSpawn(float x, float y) {
    m_x = x + 5.0f; // Center horizontally in tile
    m_y = y + 4.0f;
    m_vx = 0.0f;
    m_vy = 0.0f;
    m_state = PlayerState::Idle;
    m_facing = Direction::Right;
    m_isGrounded = false;
    m_hasTrophy = false;
    m_deathTimer = 0.0f;
    m_alive = true;
    m_jumpsRemaining = 2;   // Reset double-jump on respawn
    m_lastMoveDir = 0.0f;
}

void Player::kill() {
    if (m_state != PlayerState::Dying) {
        m_state = PlayerState::Dying;
        m_alive = false;
        m_vy = -350.0f; // Dave-style bounce up on death
        m_vx = 0.0f;
        m_deathTimer = 0.0f;
    }
}

void Player::handleInput(const Uint8* keyState, bool jumpPressed, bool jumpReleased) {
    if (m_state == PlayerState::Dying) return;

    // Track direction keys this frame
    bool leftHeld  = keyState[SDL_SCANCODE_LEFT] || keyState[SDL_SCANCODE_A];
    bool rightHeld = keyState[SDL_SCANCODE_RIGHT] || keyState[SDL_SCANCODE_D];

    m_moveDir = 0.0f;
    if (leftHeld) {
        m_moveDir -= 1.0f;
        m_facing = Direction::Left;
    }
    if (rightHeld) {
        m_moveDir += 1.0f;
        m_facing = Direction::Right;
    }

    // Remember the last direction the player was moving
    // so air momentum is preserved even when keys are released mid-jump
    if (m_moveDir != 0.0f) {
        m_lastMoveDir = m_moveDir;
    }

    // --- JUMP LOGIC ---
    // 1st jump (from ground): normal height
    // 2nd jump (in air):      tall/high jump (double-jump boost)
    if (jumpPressed && m_jumpsRemaining > 0) {
        if (m_jumpsRemaining == 2) {
            // First jump — normal height
            m_vy = PLAYER_JUMP_SPEED;          // e.g. -520
        } else {
            // Double jump — higher boost
            m_vy = PLAYER_JUMP_SPEED * 1.35f;  // ~40% taller arc
        }
        m_isGrounded = false;
        m_jumpsRemaining--;

        // Immediately apply horizontal velocity so the player moves
        // in the direction they were facing (even if A/D not held)
        float dir = (m_moveDir != 0.0f) ? m_moveDir : m_lastMoveDir;
        if (dir != 0.0f) {
            m_vx = dir * PLAYER_MOVE_SPEED;
            // Update facing
            m_facing = (dir < 0.0f) ? Direction::Left : Direction::Right;
        }
    } else if (jumpReleased && m_vy < 0.0f) {
        // Variable jump height: cutting Space early reduces arc
        m_vy *= PLAYER_JUMP_CUT_MULT;
    }

    // Jetpack: hold W or Up while airborne with fuel
    m_wantsJetpack = (keyState[SDL_SCANCODE_UP] || keyState[SDL_SCANCODE_W])
                     && (m_fuel > 0.0f);
}

void Player::update(float dt) {
    if (m_state == PlayerState::Dying) {
        m_deathTimer += dt;
        m_vy += GRAVITY * dt;
        m_y += m_vy * dt;
        return;
    }

    // --- HORIZONTAL MOVEMENT ---
    // On the ground: set vx directly from input (snappy)
    // In the air: steer if key held; otherwise preserve existing vx (momentum)
    if (m_isGrounded) {
        m_vx = m_moveDir * PLAYER_MOVE_SPEED;
    } else {
        if (m_moveDir != 0.0f) {
            // Player is actively steering in air — full control
            m_vx = m_moveDir * PLAYER_MOVE_SPEED;
        }
        // No key held → keep current vx so the player glides over pits
    }

    // Jetpack or Gravity
    if (m_wantsJetpack && m_fuel > 0.0f) {
        m_vy = JETPACK_THRUST;
        m_fuel = std::max(0.0f, m_fuel - JETPACK_BURN_RATE * dt);
        m_state = PlayerState::Flying;
    } else {
        // Standard gravity
        m_vy += GRAVITY * dt;
        if (m_vy > MAX_FALL_SPEED) {
            m_vy = MAX_FALL_SPEED;
        }

        if (!m_isGrounded) {
            m_state = (m_vy < 0) ? PlayerState::Jumping : PlayerState::Falling;
        } else if (std::abs(m_vx) > 10.0f) {
            m_state = PlayerState::Running;
        } else {
            m_state = PlayerState::Idle;
        }
    }

    // Animation timer
    m_animTimer += dt;
    if (m_state == PlayerState::Running) {
        if (m_animTimer >= 0.12f) {
            m_animTimer = 0.0f;
            m_currentFrame = (m_currentFrame == 1) ? 2 : 1;
        }
    } else if (m_state == PlayerState::Jumping || m_state == PlayerState::Falling || m_state == PlayerState::Flying) {
        m_currentFrame = 3;
    } else {
        m_currentFrame = 0; // Idle
    }
}

void Player::resolveCollisionX(Level& level) {
    if (std::abs(m_vx) < 0.0001f) return;

    // Check collision along the vertical span of the player (excluding floor/ceiling boundaries)
    float topY = m_y + 1.0f;
    float bottomY = m_y + m_height - 1.0f;
    int startTileY = static_cast<int>(std::floor(topY / TILE_SIZE));
    int endTileY = static_cast<int>(std::floor(bottomY / TILE_SIZE));

    if (m_vx > 0.0f) { // Moving right
        float rightEdge = m_x + m_width;
        int tileX = static_cast<int>(std::floor(rightEdge / TILE_SIZE));

        for (int ty = startTileY; ty <= endTileY; ++ty) {
            if (level.isSolidTile(tileX, ty)) {
                m_x = static_cast<float>(tileX * TILE_SIZE) - m_width;
                m_vx = 0.0f;
                break;
            }
        }
    } else if (m_vx < 0.0f) { // Moving left
        float leftEdge = m_x;
        int tileX = static_cast<int>(std::floor(leftEdge / TILE_SIZE));

        for (int ty = startTileY; ty <= endTileY; ++ty) {
            if (level.isSolidTile(tileX, ty)) {
                m_x = static_cast<float>((tileX + 1) * TILE_SIZE);
                m_vx = 0.0f;
                break;
            }
        }
    }

    // Keep player strictly within level horizontal boundaries
    if (m_x < 0.0f) {
        m_x = 0.0f;
        m_vx = 0.0f;
    } else if (m_x + m_width > level.getPixelWidth()) {
        m_x = static_cast<float>(level.getPixelWidth()) - m_width;
        m_vx = 0.0f;
    }
}

void Player::resolveCollisionY(Level& level) {
    // Check collision along horizontal span (excluding side edges)
    float leftX = m_x + 1.0f;
    float rightX = m_x + m_width - 1.0f;
    int startTileX = static_cast<int>(std::floor(leftX / TILE_SIZE));
    int endTileX = static_cast<int>(std::floor(rightX / TILE_SIZE));

    if (m_vy > 0.0f) { // Falling onto solid floor
        float bottomEdge = m_y + m_height;
        int tileY = static_cast<int>(std::floor(bottomEdge / TILE_SIZE));

        for (int tx = startTileX; tx <= endTileX; ++tx) {
            if (level.isSolidTile(tx, tileY)) {
                m_y = static_cast<float>(tileY * TILE_SIZE) - m_height;
                m_vy = 0.0f;
                m_isGrounded = true;
                m_jumpsRemaining = 2; // Recharge double-jump on landing
                break;
            }
        }
    } else if (m_vy < 0.0f) { // Jumping / hitting ceiling
        float topEdge = m_y;
        int tileY = static_cast<int>(std::floor(topEdge / TILE_SIZE));

        for (int tx = startTileX; tx <= endTileX; ++tx) {
            if (level.isSolidTile(tx, tileY)) {
                m_y = static_cast<float>((tileY + 1) * TILE_SIZE);
                m_vy = 0.0f;
                break;
            }
        }
    }

    // Ledge detection: if grounded and vy >= 0, check if floor is still beneath feet
    if (m_isGrounded && m_vy >= 0.0f) {
        float checkY = m_y + m_height + 2.0f;
        int tileY = static_cast<int>(std::floor(checkY / TILE_SIZE));
        bool onSolid = false;
        for (int tx = startTileX; tx <= endTileX; ++tx) {
            if (level.isSolidTile(tx, tileY)) {
                onSolid = true;
                break;
            }
        }
        m_isGrounded = onSolid;
    }
}

void Player::checkHazardAndItemCollisions(Level& level) {
    if (m_state == PlayerState::Dying) return;

    RectF pBox = getBoundingBox();

    // Check level hazards (Fire, Water, Spike) with a slightly inset fair hitbox
    RectF pCheck{ pBox.x + 3.0f, pBox.y + 4.0f, pBox.w - 6.0f, pBox.h - 6.0f };

    int startTileX = static_cast<int>(std::floor(pCheck.x / TILE_SIZE));
    int endTileX = static_cast<int>(std::floor((pCheck.x + pCheck.w) / TILE_SIZE));
    int startTileY = static_cast<int>(std::floor(pCheck.y / TILE_SIZE));
    int endTileY = static_cast<int>(std::floor((pCheck.y + pCheck.h) / TILE_SIZE));

    for (int ty = startTileY; ty <= endTileY; ++ty) {
        for (int tx = startTileX; tx <= endTileX; ++tx) {
            if (level.isHazardTile(tx, ty)) {
                RectF hBox{
                    static_cast<float>(tx * TILE_SIZE) + 4.0f,
                    static_cast<float>(ty * TILE_SIZE) + 8.0f,
                    static_cast<float>(TILE_SIZE) - 8.0f,
                    static_cast<float>(TILE_SIZE) - 8.0f
                };
                if (pCheck.intersects(hBox)) {
                    kill();
                    return;
                }
            }
        }
    }

    // Check Collectibles (Gems, Trophy, Jetpack)
    for (auto& item : level.getCollectibles()) {
        if (item.collected) continue;

        RectF itemBox{
            static_cast<float>(item.tileX * TILE_SIZE) + 2.0f,
            static_cast<float>(item.tileY * TILE_SIZE) + 2.0f,
            static_cast<float>(TILE_SIZE) - 4.0f,
            static_cast<float>(TILE_SIZE) - 4.0f
        };

        if (pBox.intersects(itemBox)) {
            item.collected = true;
            if (item.type == TileType::Gem) {
                m_gemsCollected++;
            } else if (item.type == TileType::Trophy) {
                m_hasTrophy = true;
                level.unlockDoor();
            } else if (item.type == TileType::Jetpack) {
                addFuel(100.0f);
            }
        }
    }

    // Check if fallen out of map bounds
    if (m_y > level.getPixelHeight() + 64) {
        kill();
    }
}

void Player::updatePhysicsAndCollisions(float dt, Level& level) {
    if (m_state == PlayerState::Dying) {
        return;
    }

    // 1. Move X and resolve X collisions
    m_x += m_vx * dt;
    resolveCollisionX(level);

    // 2. Move Y and resolve Y collisions
    m_y += m_vy * dt;
    resolveCollisionY(level);

    // 3. Check items and hazards
    checkHazardAndItemCollisions(level);
}

void Player::render(SDL_Renderer* renderer, const Camera& camera, AssetManager& assets) {
    RectF renderBox{ m_x - 5.0f, m_y - 4.0f, 32.0f, 32.0f };
    if (!camera.isVisible(renderBox)) return;

    SDL_Rect dstRect = camera.worldToScreen(renderBox);
    SDL_Texture* sheet = assets.getTexture("player_sheet");
    if (!sheet) return;

    int frame = clampVal(m_currentFrame, 0, 3);
    SDL_Rect srcRect{ frame * 32, 0, 32, 32 };
    SDL_RendererFlip flip = (m_facing == Direction::Left) ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;

    if (m_state == PlayerState::Dying) {
        double angle = m_deathTimer * 720.0;
        SDL_RenderCopyEx(renderer, sheet, &srcRect, &dstRect, angle, nullptr, flip);
    } else {
        SDL_RenderCopyEx(renderer, sheet, &srcRect, &dstRect, 0.0, nullptr, flip);
    }
}
