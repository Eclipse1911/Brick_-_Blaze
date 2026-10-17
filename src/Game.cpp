#if __has_include("../include/Game.h")
#include "../include/Game.h"
#else
#include "Game.h"
#endif
#include <iostream>
#include <cmath>

Game::Game() {}

Game::~Game() {
    cleanup();
}

bool Game::init() {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        std::cerr << "[Game] SDL_Init Error: " << SDL_GetError() << "\n";
        return false;
    }

    m_window = SDL_CreateWindow(
        "Dangerous Relics: The Lost Catacombs (Dave Inspired Platformer)",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        SDL_WINDOW_SHOWN
    );

    if (!m_window) {
        std::cerr << "[Game] SDL_CreateWindow Error: " << SDL_GetError() << "\n";
        return false;
    }

    m_renderer = SDL_CreateRenderer(
        m_window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );

    if (!m_renderer) {
        m_renderer = SDL_CreateRenderer(m_window, -1, SDL_RENDERER_SOFTWARE);
    }

    if (!m_renderer) {
        std::cerr << "[Game] SDL_CreateRenderer Error: " << SDL_GetError() << "\n";
        return false;
    }

    // Initialize Subsystems
    m_assets = std::make_unique<AssetManager>(m_renderer);
    m_assets->init();

    m_camera = std::make_unique<Camera>(SCREEN_WIDTH, SCREEN_HEIGHT);
    m_level = std::make_unique<Level>();
    m_dialogue = std::make_unique<DialogueSystem>();
    m_hud = std::make_unique<HUD>();

    m_fullStoryText = 
        "THE EXPEDITION BEGINS...\n\n"
        "Deep beneath the Forgotten Citadel lie five perilous chambers,\n"
        "sealed away by ancient clockwork sentinels.\n\n"
        "Legend says only the Golden Trophy can unlock the exit doors,\n"
        "and legendary treasure awaits those brave enough to venture within.\n\n"
        "Armed with your wits, quick reflexes, and an experimental jetpack,\n"
        "you step forward into the shadows...\n";

    m_isRunning = true;
    m_state = GameState::MainMenu;
    return true;
}

void Game::cleanup() {
    m_enemies.clear();
    m_npcs.clear();
    m_dialogue.reset();
    m_hud.reset();
    m_player.reset();
    m_level.reset();
    m_camera.reset();
    m_assets.reset();

    if (m_renderer) {
        SDL_DestroyRenderer(m_renderer);
        m_renderer = nullptr;
    }
    if (m_window) {
        SDL_DestroyWindow(m_window);
        m_window = nullptr;
    }

    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
}

void Game::startNewGame() {
    m_score = 0;
    m_lives = 3;
    m_currentLevel = 1;
    loadLevel(m_currentLevel);
    m_state = GameState::Playing;
}

void Game::setupLevelNPCs(int levelNum) {
    m_npcs.clear();
    const auto& spawns = m_level->getNPCSpawns();
    if (spawns.empty()) return;

    for (size_t i = 0; i < spawns.size(); ++i) {
        Vec2 pos = spawns[i];
        NPCData data;

        if (levelNum == 1) {
            data.name = "Old Explorer Barnaby";
            data.questType = QuestType::HintOnly;
            data.questState = QuestState::Completed;
            data.introLines = {
                { "Barnaby", "Greetings, lad! Welcome to the ancient Catacombs." },
                { "Barnaby", "You must find the Golden Trophy in this chamber to unlock the Door." },
                { "Barnaby", "Beware the burning fires below! One misstep and you're toast." },
                { "Barnaby", "Press SPACE to jump. Tapping it lightly makes a shorter hop!" }
            };
            m_npcs.push_back(std::make_unique<NPC>(pos.x, pos.y, data));
        } else if (levelNum == 2) {
            data.name = "Scout Jennifer";
            data.questType = QuestType::CollectGems;
            data.questState = QuestState::NotStarted;
            data.requiredGems = 5;
            data.introLines = {
                { "Jennifer", "Halt! You look capable. I am stranded here without supplies." },
                { "Jennifer", "If you bring me 5 sparkling blue gems from this cavern," },
                { "Jennifer", "I will reward you with an Extra Life from my medical kit!" }
            };
            data.inProgressLines = {
                { "Jennifer", "You don't have 5 gems yet! Keep searching the ledges." }
            };
            data.completedLines = {
                { "Jennifer", "Splendid work! Here is an Extra Life. May it keep you safe!" }
            };
            m_npcs.push_back(std::make_unique<NPC>(pos.x, pos.y, data));
        } else if (levelNum == 3) {
            data.name = "Mechanic Silas";
            data.questType = QuestType::GrantReward;
            data.questState = QuestState::NotStarted;
            data.introLines = {
                { "Silas", "Ah, another seeker of relics! You'll need extra thrust ahead." },
                { "Silas", "Take this high-octane rocket fuel for your jetpack." },
                { "Silas", "Hold UP or W while airborne to soar over those deep spike chasms!" }
            };
            data.completedLines = {
                { "Silas", "Safe skies ahead, friend! Don't look down." }
            };
            m_npcs.push_back(std::make_unique<NPC>(pos.x, pos.y, data));
        } else if (levelNum == 4) {
            data.name = "Grand Scholar Elric";
            data.questType = QuestType::HintOnly;
            data.questState = QuestState::Completed;
            data.introLines = {
                { "Elric", "We are nearing the inner Sanctum of the Clockwork Guardians!" },
                { "Elric", "The drones here patrol relentlessly. Time your jumps precisely." },
                { "Elric", "Remember: The Exit Door will only open once the Trophy is secured!" }
            };
            m_npcs.push_back(std::make_unique<NPC>(pos.x, pos.y, data));
        } else {
            data.name = "Chamber Hermit";
            data.questType = QuestType::HintOnly;
            data.questState = QuestState::Completed;
            data.introLines = {
                { "Hermit", "The final trial is before you! Cross the molten lake and claim the relic!" }
            };
            m_npcs.push_back(std::make_unique<NPC>(pos.x, pos.y, data));
        }
    }
}

void Game::loadLevel(int levelNum) {
    m_enemies.clear();
    m_npcs.clear();

    std::string path = "levels/level" + std::to_string(levelNum) + ".txt";
    if (!m_level->loadFromFile(path)) {
        std::cerr << "[Game] Warning: Failed to load " << path << ". Generating fallback boundary.\n";
    }

    // Set camera bounds
    m_camera->setLevelBounds(m_level->getPixelWidth(), m_level->getPixelHeight());

    // Spawn player
    Vec2 pSpawn = m_level->getPlayerSpawn();
    if (!m_player) {
        m_player = std::make_unique<Player>(pSpawn.x, pSpawn.y);
    } else {
        m_player->resetToSpawn(pSpawn.x, pSpawn.y);
    }
    m_camera->update(m_player->getX() + 11.0f, m_player->getY() + 14.0f);

    // Setup Enemies
    for (const auto& espawn : m_level->getEnemySpawns()) {
        m_enemies.push_back(std::make_unique<Enemy>(espawn.x, espawn.y, 160.0f));
    }

    // Setup NPCs
    setupLevelNPCs(levelNum);
}

void Game::onPlayerDeath() {
    m_lives--;
    if (m_lives <= 0) {
        m_state = GameState::GameOver;
    } else {
        Vec2 pSpawn = m_level->getPlayerSpawn();
        m_player->resetToSpawn(pSpawn.x, pSpawn.y);
        m_camera->update(m_player->getX() + 11.0f, m_player->getY() + 14.0f);
    }
}

void Game::checkDoorEntry() {
    if (!m_level->isDoorUnlocked()) return;

    SDL_Point door = m_level->getDoorPos();
    if (door.x < 0) return;

    RectF doorBox{
        static_cast<float>(door.x * TILE_SIZE) + 4.0f,
        static_cast<float>(door.y * TILE_SIZE),
        static_cast<float>(TILE_SIZE) - 8.0f,
        static_cast<float>(TILE_SIZE)
    };

    if (m_player->getBoundingBox().intersects(doorBox)) {
        m_score += 1000; // Level completion bonus
        if (m_currentLevel >= m_maxLevels) {
            m_state = GameState::GameWon;
        } else {
            m_state = GameState::LevelComplete;
        }
    }
}

void Game::processEvents() {
    m_jumpPressedThisFrame = false;
    m_jumpReleasedThisFrame = false;

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            m_isRunning = false;
            return;
        }

        if (event.type == SDL_KEYDOWN) {
            if (event.key.keysym.sym == SDLK_ESCAPE) {
                if (m_state == GameState::Playing || m_state == GameState::Dialogue) {
                    m_state = GameState::MainMenu;
                } else {
                    m_isRunning = false;
                }
            }

            if (m_state == GameState::MainMenu) {
                if (event.key.keysym.sym == SDLK_RETURN || event.key.keysym.sym == SDLK_SPACE) {
                    m_state = GameState::StoryIntro;
                    m_storyTimer = 0.0f;
                    m_storyCharsRevealed = 0;
                } else if (event.key.keysym.sym == SDLK_q) {
                    m_isRunning = false;
                }
            } else if (m_state == GameState::StoryIntro) {
                if (event.key.keysym.sym == SDLK_RETURN || event.key.keysym.sym == SDLK_SPACE) {
                    if (m_storyCharsRevealed < m_fullStoryText.length()) {
                        m_storyCharsRevealed = m_fullStoryText.length();
                    } else {
                        startNewGame();
                    }
                }
            } else if (m_state == GameState::Playing) {
                // SPACE = jump trigger
                if (event.key.keysym.sym == SDLK_SPACE ||
                    event.key.keysym.sym == SDLK_w ||
                    event.key.keysym.sym == SDLK_UP) {
                    m_jumpPressedThisFrame = true;
                }

                // Check NPC talk trigger 'E'
                if (event.key.keysym.sym == SDLK_e) {
                    RectF pBox = m_player->getBoundingBox();
                    for (auto& npc : m_npcs) {
                        if (npc->isPlayerNearby(pBox)) {
                            m_state = GameState::Dialogue;

                            // Check quest logic
                            auto& data = npc->getData();
                            if (data.questType == QuestType::CollectGems && data.questState == QuestState::NotStarted) {
                                data.questState = QuestState::InProgress;
                            } else if (data.questType == QuestType::CollectGems && data.questState == QuestState::InProgress) {
                                if (m_player->getGemsCollected() >= data.requiredGems) {
                                    m_player->deductGems(data.requiredGems);
                                    data.questState = QuestState::Completed;
                                    m_lives++; // Reward: extra life
                                }
                            } else if (data.questType == QuestType::GrantReward && data.questState == QuestState::NotStarted) {
                                data.questState = QuestState::Completed;
                                m_player->addFuel(100.0f); // Reward: Jetpack refuel
                            }

                            m_dialogue->startDialogue(npc->getCurrentDialogueLines(), [this]() {
                                m_state = GameState::Playing;
                            });
                            break;
                        }
                    }
                }
            } else if (m_state == GameState::Dialogue) {
                m_dialogue->handleInput(event.key.keysym.sym);
            } else if (m_state == GameState::LevelComplete) {
                if (event.key.keysym.sym == SDLK_RETURN || event.key.keysym.sym == SDLK_SPACE) {
                    m_currentLevel++;
                    loadLevel(m_currentLevel);
                    m_state = GameState::Playing;
                }
            } else if (m_state == GameState::GameOver || m_state == GameState::GameWon) {
                if (event.key.keysym.sym == SDLK_RETURN || event.key.keysym.sym == SDLK_SPACE) {
                    m_state = GameState::MainMenu;
                } else if (event.key.keysym.sym == SDLK_q) {
                    m_isRunning = false;
                }
            }
        }

        if (event.type == SDL_KEYUP) {
            // Release jump cut (Space / W / Up)
            if (event.key.keysym.sym == SDLK_SPACE ||
                event.key.keysym.sym == SDLK_w ||
                event.key.keysym.sym == SDLK_UP) {
                m_jumpReleasedThisFrame = true;
            }
        }
    }
}

void Game::update(float dt) {
    if (m_state == GameState::StoryIntro) {
        if (m_storyCharsRevealed < m_fullStoryText.length()) {
            m_storyTimer += dt;
            if (m_storyTimer >= 0.03f) {
                m_storyTimer = 0.0f;
                m_storyCharsRevealed++;
            }
        }
        return;
    }

    if (m_state == GameState::Dialogue) {
        m_dialogue->update(dt);
        return;
    }

    if (m_state != GameState::Playing) return;

    // Handle Player Continuous Input
    const Uint8* keyState = SDL_GetKeyboardState(nullptr);
    m_player->handleInput(keyState, m_jumpPressedThisFrame, m_jumpReleasedThisFrame);

    // Update Player physics & collisions
    m_player->update(dt);
    m_player->updatePhysicsAndCollisions(dt, *m_level);

    // Check if player died and death animation finished
    if (m_player->isDying() && m_player->isDeadFinished()) {
        onPlayerDeath();
        return;
    }

    // Check Enemy patrols & collision
    RectF pBox = m_player->getBoundingBox();
    for (auto& enemy : m_enemies) {
        enemy->updatePatrol(dt, *m_level);
        if (!m_player->isDying() && enemy->checkPlayerCollision(pBox)) {
            m_player->kill();
        }
    }

    // Update NPCs
    for (auto& npc : m_npcs) {
        npc->update(dt);
    }

    // Update Level animations & check door entry
    m_level->update(dt);
    checkDoorEntry();

    // Camera follow player smoothly
    m_camera->update(m_player->getX() + 11.0f, m_player->getY() + 14.0f);
}

void Game::render() {
    // Clear screen to deep cavern slate
    SDL_SetRenderDrawColor(m_renderer, 14, 16, 24, 255);
    SDL_RenderClear(m_renderer);

    switch (m_state) {
        case GameState::MainMenu:
            renderMainMenu();
            break;
        case GameState::StoryIntro:
            renderStoryIntro();
            break;
        case GameState::Playing:
        case GameState::Dialogue: {
            // 1. Render Level & Collectibles
            m_level->render(m_renderer, *m_camera, *m_assets);

            // 2. Render NPCs
            for (auto& npc : m_npcs) {
                npc->render(m_renderer, *m_camera, *m_assets);
            }

            // 3. Render Enemies
            for (auto& enemy : m_enemies) {
                enemy->render(m_renderer, *m_camera, *m_assets);
            }

            // 4. Render Player
            m_player->render(m_renderer, *m_camera, *m_assets);

            // 5. Render HUD Banner
            m_hud->render(
                m_renderer,
                *m_assets,
                m_score + (m_player->getGemsCollected() * 100),
                m_lives,
                m_currentLevel,
                m_player->getFuel(),
                m_player->hasTrophy(),
                m_player->getGemsCollected()
            );

            // 6. Render Dialogue Box overlay if talking
            if (m_state == GameState::Dialogue) {
                m_dialogue->render(m_renderer, *m_assets);
            }
            break;
        }
        case GameState::LevelComplete:
            renderLevelCompleteScreen();
            break;
        case GameState::GameOver:
            renderGameOverScreen();
            break;
        case GameState::GameWon:
            renderGameWonScreen();
            break;
    }

    SDL_RenderPresent(m_renderer);
}

void Game::renderMainMenu() {
    // Retro Title Header
    m_assets->renderText("DANGEROUS RELICS", 220, 100, SDL_Color{255, 215, 0, 255}, 4);
    m_assets->renderText("THE LOST CATACOMBS", 300, 160, SDL_Color{200, 220, 255, 255}, 2);

    // Decorative frame
    SDL_Rect frame{ 180, 230, 664, 270 };
    SDL_SetRenderDrawColor(m_renderer, 40, 45, 65, 255);
    SDL_RenderDrawRect(m_renderer, &frame);

    // Instructions & Controls
    m_assets->renderText("CONTROLS:", 220, 255, SDL_Color{255, 180, 50, 255}, 2);
    m_assets->renderText("- Move: A / D or LEFT / RIGHT arrows", 240, 290, SDL_Color{230, 230, 240, 255}, 2);
    m_assets->renderText("- Jump: SPACE or W / UP (Variable height!)", 240, 320, SDL_Color{230, 230, 240, 255}, 2);
    m_assets->renderText("- Jetpack: Hold UP / SPACE while holding fuel", 240, 350, SDL_Color{230, 230, 240, 255}, 2);
    m_assets->renderText("- Talk to NPCs: E (When near)", 240, 380, SDL_Color{230, 230, 240, 255}, 2);
    m_assets->renderText("- Objective: Grab the Golden Trophy & enter Door!", 240, 410, SDL_Color{100, 240, 150, 255}, 2);

    // Blinking Start prompt
    Uint32 ticks = SDL_GetTicks();
    if ((ticks / 500) % 2 == 0) {
        m_assets->renderText(">> PRESS ENTER OR SPACE TO START <<", 230, 530, SDL_Color{255, 255, 255, 255}, 2);
    }
    m_assets->renderText("[Press Q to Quit]", 430, 575, SDL_Color{140, 150, 170, 255}, 1);
}

void Game::renderStoryIntro() {
    // Story title
    m_assets->renderText("PROLOGUE", 440, 60, SDL_Color{255, 215, 0, 255}, 3);

    // Semi-transparent parchment panel
    SDL_Rect panel{ 80, 120, SCREEN_WIDTH - 160, 420 };
    SDL_SetRenderDrawColor(m_renderer, 22, 26, 38, 255);
    SDL_RenderFillRect(m_renderer, &panel);
    SDL_SetRenderDrawColor(m_renderer, 80, 95, 130, 255);
    SDL_RenderDrawRect(m_renderer, &panel);

    // Typewriter text
    std::string revealed = m_fullStoryText.substr(0, m_storyCharsRevealed);
    m_assets->renderText(revealed, 110, 150, SDL_Color{225, 235, 250, 255}, 2);

    // Continue prompt
    if (m_storyCharsRevealed >= m_fullStoryText.length()) {
        Uint32 ticks = SDL_GetTicks();
        if ((ticks / 400) % 2 == 0) {
            m_assets->renderText("[Press ENTER to Enter Level 1]", 330, 500, SDL_Color{255, 235, 80, 255}, 2);
        }
    } else {
        m_assets->renderText("[Press SPACE / ENTER to reveal all]", 340, 500, SDL_Color{140, 160, 180, 255}, 1);
    }
}

void Game::renderLevelCompleteScreen() {
    m_assets->renderText("LEVEL COMPLETED!", 260, 180, SDL_Color{80, 240, 120, 255}, 4);

    std::string bonusMsg = "Chamber Cleared! +1000 Bonus Points";
    m_assets->renderText(bonusMsg, 300, 270, SDL_Color{255, 220, 80, 255}, 2);

    std::string scoreMsg = "Current Score: " + std::to_string(m_score + (m_player ? m_player->getGemsCollected() * 100 : 0));
    m_assets->renderText(scoreMsg, 370, 320, SDL_Color{220, 230, 250, 255}, 2);

    Uint32 ticks = SDL_GetTicks();
    if ((ticks / 400) % 2 == 0) {
        m_assets->renderText(">> PRESS ENTER FOR NEXT LEVEL <<", 270, 430, SDL_Color{255, 255, 255, 255}, 2);
    }
}

void Game::renderGameOverScreen() {
    m_assets->renderText("GAME OVER", 340, 180, SDL_Color{240, 45, 45, 255}, 4);

    std::string finalMsg = "You perished in Chamber " + std::to_string(m_currentLevel);
    m_assets->renderText(finalMsg, 370, 270, SDL_Color{200, 200, 220, 255}, 2);

    std::string scoreMsg = "Final Score: " + std::to_string(m_score);
    m_assets->renderText(scoreMsg, 400, 320, SDL_Color{255, 215, 60, 255}, 2);

    Uint32 ticks = SDL_GetTicks();
    if ((ticks / 500) % 2 == 0) {
        m_assets->renderText("PRESS ENTER TO RETRY", 330, 420, SDL_Color{255, 255, 255, 255}, 2);
    }
    m_assets->renderText("[Press Q to Quit to Desktop]", 380, 470, SDL_Color{140, 150, 170, 255}, 1);
}

void Game::renderGameWonScreen() {
    m_assets->renderText("VICTORY!", 380, 130, SDL_Color{255, 215, 30, 255}, 4);
    m_assets->renderText("ALL 5 CATACOMBS CONQUERED!", 250, 210, SDL_Color{90, 220, 255, 255}, 2);

    std::string loreMsg = 
        "You retrieved all sacred relics and escaped the labyrinth alive!\n"
        "The ancient kingdom is restored and songs will be sung of your courage.";
    m_assets->renderText(loreMsg, 160, 280, SDL_Color{220, 235, 255, 255}, 2);

    std::string finalScore = "GRAND TOTAL SCORE: " + std::to_string(m_score + 5000);
    m_assets->renderText(finalScore, 300, 380, SDL_Color{255, 230, 60, 255}, 2);

    Uint32 ticks = SDL_GetTicks();
    if ((ticks / 500) % 2 == 0) {
        m_assets->renderText("PRESS ENTER TO RETURN TO MAIN MENU", 250, 480, SDL_Color{255, 255, 255, 255}, 2);
    }
}

void Game::run() {
    Uint64 lastTime = SDL_GetPerformanceCounter();
    double accumulator = 0.0;
    const double dt = FIXED_TIMESTEP;

    while (m_isRunning) {
        Uint64 currentTime = SDL_GetPerformanceCounter();
        double frameTime = static_cast<double>(currentTime - lastTime) / static_cast<double>(SDL_GetPerformanceFrequency());
        lastTime = currentTime;

        // Cap max frame time to avoid spiral of death
        if (frameTime > 0.1) {
            frameTime = 0.1;
        }

        accumulator += frameTime;

        processEvents();

        while (accumulator >= dt) {
            update(static_cast<float>(dt));
            accumulator -= dt;
        }

        render();
    }
}
