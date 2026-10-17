#pragma once

#include "Common.h"
#include "AssetManager.h"
#include <string>
#include <vector>
#include <functional>

enum class QuestType {
    None,
    HintOnly,
    CollectGems,
    GrantReward
};

enum class QuestState {
    NotStarted,
    InProgress,
    Completed
};

struct DialogueLine {
    std::string speaker;
    std::string text;
};

struct NPCData {
    std::string name;
    QuestType questType{QuestType::None};
    QuestState questState{QuestState::NotStarted};
    int requiredGems{5};
    std::vector<DialogueLine> introLines;
    std::vector<DialogueLine> inProgressLines;
    std::vector<DialogueLine> completedLines;
};

class DialogueSystem {
public:
    DialogueSystem();

    void startDialogue(const std::vector<DialogueLine>& lines, std::function<void()> onComplete = nullptr);
    void handleInput(SDL_Keycode key);
    void update(float dt);
    void render(SDL_Renderer* renderer, AssetManager& assets);

    bool isActive() const { return m_active; }
    void closeDialogue();

private:
    bool m_active{false};
    std::vector<DialogueLine> m_lines;
    size_t m_currentLineIndex{0};
    std::string m_displayedText;
    float m_charTimer{0.0f};
    size_t m_revealedChars{0};
    std::function<void()> m_onCompleteCallback;
};
