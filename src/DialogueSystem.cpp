#if __has_include("../include/DialogueSystem.h")
#include "../include/DialogueSystem.h"
#else
#include "DialogueSystem.h"
#endif
#include <iostream>

DialogueSystem::DialogueSystem() {}

void DialogueSystem::startDialogue(const std::vector<DialogueLine>& lines, std::function<void()> onComplete) {
    if (lines.empty()) return;
    m_lines = lines;
    m_currentLineIndex = 0;
    m_active = true;
    m_revealedChars = 0;
    m_charTimer = 0.0f;
    m_displayedText = "";
    m_onCompleteCallback = onComplete;
}

void DialogueSystem::closeDialogue() {
    m_active = false;
    m_lines.clear();
    if (m_onCompleteCallback) {
        m_onCompleteCallback();
        m_onCompleteCallback = nullptr;
    }
}

void DialogueSystem::handleInput(SDL_Keycode key) {
    if (!m_active) return;

    if (key == SDLK_e || key == SDLK_SPACE || key == SDLK_RETURN) {
        const auto& fullText = m_lines[m_currentLineIndex].text;
        // If line is not completely revealed yet, finish typing immediately
        if (m_revealedChars < fullText.length()) {
            m_revealedChars = fullText.length();
            m_displayedText = fullText;
        } else {
            // Next line
            m_currentLineIndex++;
            if (m_currentLineIndex >= m_lines.size()) {
                closeDialogue();
            } else {
                m_revealedChars = 0;
                m_charTimer = 0.0f;
                m_displayedText = "";
            }
        }
    }
}

void DialogueSystem::update(float dt) {
    if (!m_active || m_currentLineIndex >= m_lines.size()) return;

    const auto& fullText = m_lines[m_currentLineIndex].text;
    if (m_revealedChars < fullText.length()) {
        m_charTimer += dt;
        if (m_charTimer >= 0.025f) { // Fast, satisfying typewriter speed
            m_charTimer = 0.0f;
            m_revealedChars++;
            m_displayedText = fullText.substr(0, m_revealedChars);
        }
    }
}

void DialogueSystem::render(SDL_Renderer* renderer, AssetManager& assets) {
    if (!m_active || m_currentLineIndex >= m_lines.size()) return;

    // Dialogue Box container at bottom of screen
    int boxX = 60;
    int boxY = SCREEN_HEIGHT - 170;
    int boxW = SCREEN_WIDTH - 120;
    int boxH = 140;

    // Semi-transparent dark background
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_Rect bgRect{ boxX, boxY, boxW, boxH };
    SDL_SetRenderDrawColor(renderer, 15, 20, 30, 235);
    SDL_RenderFillRect(renderer, &bgRect);

    // Golden border
    SDL_SetRenderDrawColor(renderer, 240, 195, 45, 255);
    SDL_RenderDrawRect(renderer, &bgRect);
    SDL_Rect innerRect{ boxX + 2, boxY + 2, boxW - 4, boxH - 4 };
    SDL_SetRenderDrawColor(renderer, 70, 75, 95, 255);
    SDL_RenderDrawRect(renderer, &innerRect);

    // Speaker Name Tag
    const auto& curLine = m_lines[m_currentLineIndex];
    int badgeW = 200;
    int badgeH = 26;
    SDL_Rect badgeRect{ boxX + 20, boxY - 14, badgeW, badgeH };
    SDL_SetRenderDrawColor(renderer, 210, 45, 45, 255);
    SDL_RenderFillRect(renderer, &badgeRect);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawRect(renderer, &badgeRect);

    assets.renderText(curLine.speaker, boxX + 30, boxY - 10, SDL_Color{255, 255, 255, 255}, 2);

    // Text Content (handles multi-line text)
    assets.renderText(m_displayedText, boxX + 25, boxY + 26, SDL_Color{230, 235, 245, 255}, 2);

    // Prompt to advance
    assets.renderText("[Press E / Space to continue]", boxX + boxW - 320, boxY + boxH - 22, SDL_Color{160, 175, 190, 255}, 1);
}
