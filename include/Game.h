#pragma once

#include "Common.h"
#include "Camera.h"
#include "AssetManager.h"
#include "Level.h"
#include "Player.h"
#include "Enemy.h"
#include "NPC.h"
#include "DialogueSystem.h"
#include "HUD.h"
#include <vector>
#include <memory>
#include <string>

class Game {
public:
    Game();
    ~Game();

    bool init();
    void run();
    void cleanup();

private:
    void processEvents();
    void update(float dt);
    void render();

    // State transitions & level loading
    void startNewGame();
    void loadLevel(int levelNum);
    void setupLevelNPCs(int levelNum);
    void onPlayerDeath();
    void checkDoorEntry();

    // Screens
    void renderMainMenu();
    void renderStoryIntro();
    void renderLevelCompleteScreen();
    void renderGameOverScreen();
    void renderGameWonScreen();

    // SDL Core
    SDL_Window* m_window{nullptr};
    SDL_Renderer* m_renderer{nullptr};
    bool m_isRunning{false};

    // Subsystems
    std::unique_ptr<AssetManager> m_assets;
    std::unique_ptr<Camera> m_camera;
    std::unique_ptr<Level> m_level;
    std::unique_ptr<Player> m_player;
    std::unique_ptr<DialogueSystem> m_dialogue;
    std::unique_ptr<HUD> m_hud;

    // Entities in current level
    std::vector<std::unique_ptr<Enemy>> m_enemies;
    std::vector<std::unique_ptr<NPC>> m_npcs;

    // Game stats
    GameState m_state{GameState::MainMenu};
    int m_currentLevel{1};
    const int m_maxLevels{5};
    int m_score{0};
    int m_lives{3};

    // Input state
    bool m_jumpPressedThisFrame{false};
    bool m_jumpReleasedThisFrame{false};

    // Story intro typewriter state
    float m_storyTimer{0.0f};
    size_t m_storyCharsRevealed{0};
    std::string m_fullStoryText;
};
