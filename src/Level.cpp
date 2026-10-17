#if __has_include("../include/Level.h")
#include "../include/Level.h"
#else
#include "Level.h"
#endif
#include <fstream>
#include <iostream>
#include <cmath>

Level::Level() {}

bool Level::loadFromFile(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "[Level] Error: Could not open level map at " << filePath << "\n";
        return false;
    }

    m_tiles.clear();
    m_collectibles.clear();
    m_enemySpawns.clear();
    m_npcSpawns.clear();
    m_doorUnlocked = false;

    std::vector<std::string> lines;
    std::string line;
    size_t maxWidth = 0;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back(); // Handle Windows CRLF
        }
        if (line.empty()) continue;
        lines.push_back(line);
        maxWidth = std::max(maxWidth, line.length());
    }

    m_height = static_cast<int>(lines.size());
    m_width = static_cast<int>(maxWidth);

    if (m_height == 0 || m_width == 0) {
        std::cerr << "[Level] Error: Level map is empty: " << filePath << "\n";
        return false;
    }

    m_tiles.resize(m_height, std::vector<TileType>(m_width, TileType::Empty));

    for (int y = 0; y < m_height; ++y) {
        const std::string& row = lines[y];
        for (int x = 0; x < m_width; ++x) {
            char ch = (x < static_cast<int>(row.length())) ? row[x] : ' ';
            TileType t = static_cast<TileType>(ch);

            switch (t) {
                case TileType::PlayerStart:
                    m_playerSpawn = Vec2{ static_cast<float>(x * TILE_SIZE), static_cast<float>(y * TILE_SIZE) };
                    m_tiles[y][x] = TileType::Empty;
                    break;
                case TileType::Enemy:
                    m_enemySpawns.push_back(Vec2{ static_cast<float>(x * TILE_SIZE), static_cast<float>(y * TILE_SIZE) });
                    m_tiles[y][x] = TileType::Empty;
                    break;
                case TileType::NPC:
                    m_npcSpawns.push_back(Vec2{ static_cast<float>(x * TILE_SIZE), static_cast<float>(y * TILE_SIZE) });
                    m_tiles[y][x] = TileType::Empty;
                    break;
                case TileType::Door:
                    m_doorPos = SDL_Point{ x, y };
                    m_tiles[y][x] = TileType::Door;
                    break;
                case TileType::Gem:
                case TileType::Trophy:
                case TileType::Jetpack:
                    // Treat as collectible items
                    m_collectibles.push_back(Collectible{ x, y, t, false, 0.0f });
                    m_tiles[y][x] = TileType::Empty;
                    break;
                case TileType::Brick:
                case TileType::Fire:
                case TileType::Water:
                case TileType::Spike:
                    m_tiles[y][x] = t;
                    break;
                default:
                    m_tiles[y][x] = TileType::Empty;
                    break;
            }
        }
    }

    std::cout << "[Level] Loaded map '" << filePath << "' (" << m_width << "x" << m_height 
              << " tiles). Player at (" << m_playerSpawn.x << ", " << m_playerSpawn.y << ").\n";
    return true;
}

void Level::update(float dt) {
    m_animTimer += dt;
    for (auto& c : m_collectibles) {
        if (!c.collected) {
            c.bobTimer += dt;
        }
    }
}

TileType Level::getTile(int tileX, int tileY) const {
    if (tileX < 0 || tileX >= m_width || tileY < 0 || tileY >= m_height) {
        return TileType::Brick; // Out of bounds is solid
    }
    return m_tiles[tileY][tileX];
}

void Level::setTile(int tileX, int tileY, TileType type) {
    if (tileX >= 0 && tileX < m_width && tileY >= 0 && tileY < m_height) {
        m_tiles[tileY][tileX] = type;
    }
}

bool Level::isSolidTile(int tileX, int tileY) const {
    TileType t = getTile(tileX, tileY);
    return (t == TileType::Brick);
}

bool Level::isHazardTile(int tileX, int tileY) const {
    TileType t = getTile(tileX, tileY);
    return (t == TileType::Fire || t == TileType::Water || t == TileType::Spike);
}

void Level::render(SDL_Renderer* renderer, const Camera& camera, AssetManager& assets) {
    // Only render tiles visible within camera viewport
    int startCol = std::max(0, static_cast<int>(camera.getX()) / TILE_SIZE);
    int endCol = std::min(m_width - 1, (static_cast<int>(camera.getX()) + SCREEN_WIDTH) / TILE_SIZE + 1);
    int startRow = std::max(0, static_cast<int>(camera.getY()) / TILE_SIZE);
    int endRow = std::min(m_height - 1, (static_cast<int>(camera.getY()) + SCREEN_HEIGHT) / TILE_SIZE + 1);

    for (int y = startRow; y <= endRow; ++y) {
        for (int x = startCol; x <= endCol; ++x) {
            TileType t = m_tiles[y][x];
            if (t == TileType::Empty) continue;

            RectF worldRect{
                static_cast<float>(x * TILE_SIZE),
                static_cast<float>(y * TILE_SIZE),
                static_cast<float>(TILE_SIZE),
                static_cast<float>(TILE_SIZE)
            };

            SDL_Rect screenRect = camera.worldToScreen(worldRect);

            switch (t) {
                case TileType::Brick: {
                    SDL_Texture* tex = assets.getTexture("tile_brick");
                    if (tex) SDL_RenderCopy(renderer, tex, nullptr, &screenRect);
                    break;
                }
                case TileType::Door: {
                    SDL_Texture* tex = m_doorUnlocked ? assets.getTexture("tile_door_open")
                                                      : assets.getTexture("tile_door_closed");
                    if (tex) SDL_RenderCopy(renderer, tex, nullptr, &screenRect);
                    break;
                }
                case TileType::Fire: {
                    SDL_Texture* tex = assets.getTexture("tile_fire");
                    // Slight flame flicker animation
                    SDL_RendererFlip flip = (static_cast<int>(m_animTimer * 8.0f) % 2 == 0) ? SDL_FLIP_NONE : SDL_FLIP_HORIZONTAL;
                    if (tex) SDL_RenderCopyEx(renderer, tex, nullptr, &screenRect, 0.0, nullptr, flip);
                    break;
                }
                case TileType::Water: {
                    SDL_Texture* tex = assets.getTexture("tile_water");
                    if (tex) SDL_RenderCopy(renderer, tex, nullptr, &screenRect);
                    break;
                }
                case TileType::Spike: {
                    SDL_Texture* tex = assets.getTexture("tile_spike");
                    if (tex) SDL_RenderCopy(renderer, tex, nullptr, &screenRect);
                    break;
                }
                default:
                    break;
            }
        }
    }

    // Render Collectibles with gentle bobbing
    for (const auto& c : m_collectibles) {
        if (c.collected) continue;

        float bobOffset = std::sin(c.bobTimer * 4.0f) * 3.0f;
        RectF worldRect{
            static_cast<float>(c.tileX * TILE_SIZE),
            static_cast<float>(c.tileY * TILE_SIZE) + bobOffset,
            static_cast<float>(TILE_SIZE),
            static_cast<float>(TILE_SIZE)
        };

        if (camera.isVisible(worldRect)) {
            SDL_Rect screenRect = camera.worldToScreen(worldRect);
            std::string texKey;
            if (c.type == TileType::Gem) texKey = "tile_gem";
            else if (c.type == TileType::Trophy) texKey = "tile_trophy";
            else if (c.type == TileType::Jetpack) texKey = "tile_jetpack";

            SDL_Texture* tex = assets.getTexture(texKey);
            if (tex) {
                SDL_RenderCopy(renderer, tex, nullptr, &screenRect);
            }
        }
    }
}
