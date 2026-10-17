#pragma once

#include "Common.h"
#include "Camera.h"
#include "AssetManager.h"
#include <vector>
#include <string>

struct Collectible {
    int tileX;
    int tileY;
    TileType type;
    bool collected{false};
    float bobTimer{0.0f};
};

class Level {
public:
    Level();

    bool loadFromFile(const std::string& filePath);
    void update(float dt);
    void render(SDL_Renderer* renderer, const Camera& camera, AssetManager& assets);

    // Queries
    int getWidthInTiles() const { return m_width; }
    int getHeightInTiles() const { return m_height; }
    int getPixelWidth() const { return m_width * TILE_SIZE; }
    int getPixelHeight() const { return m_height * TILE_SIZE; }

    TileType getTile(int tileX, int tileY) const;
    void setTile(int tileX, int tileY, TileType type);
    bool isSolidTile(int tileX, int tileY) const;
    bool isHazardTile(int tileX, int tileY) const;

    // Spawns extracted during map load
    Vec2 getPlayerSpawn() const { return m_playerSpawn; }
    const std::vector<Vec2>& getEnemySpawns() const { return m_enemySpawns; }
    const std::vector<Vec2>& getNPCSpawns() const { return m_npcSpawns; }
    SDL_Point getDoorPos() const { return m_doorPos; }

    bool isDoorUnlocked() const { return m_doorUnlocked; }
    void unlockDoor() { m_doorUnlocked = true; }
    void lockDoor() { m_doorUnlocked = false; }

    std::vector<Collectible>& getCollectibles() { return m_collectibles; }

private:
    int m_width{0};
    int m_height{0};
    std::vector<std::vector<TileType>> m_tiles;
    std::vector<Collectible> m_collectibles;

    Vec2 m_playerSpawn{64.0f, 64.0f};
    std::vector<Vec2> m_enemySpawns;
    std::vector<Vec2> m_npcSpawns;
    SDL_Point m_doorPos{-1, -1};
    bool m_doorUnlocked{false};

    float m_animTimer{0.0f}; // For pulsing gems & flickering fire
};
