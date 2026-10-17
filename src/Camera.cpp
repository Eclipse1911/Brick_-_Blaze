#if __has_include("../include/Camera.h")
#include "../include/Camera.h"
#else
#include "Camera.h"
#endif
#include <algorithm>

Camera::Camera(int screenWidth, int screenHeight)
    : m_screenWidth(screenWidth), m_screenHeight(screenHeight) {}

void Camera::setLevelBounds(int levelWidthInPixels, int levelHeightInPixels) {
    m_maxBoundX = std::max(0, levelWidthInPixels - m_screenWidth);
    m_maxBoundY = std::max(0, levelHeightInPixels - m_screenHeight);
}

void Camera::update(float targetCenterX, float targetCenterY) {
    // Center camera on target
    float desiredX = targetCenterX - (m_screenWidth / 2.0f);
    float desiredY = targetCenterY - (m_screenHeight / 2.0f);

    // Smooth camera lerp or direct clamping
    m_x = clampVal(desiredX, 0.0f, static_cast<float>(m_maxBoundX));
    m_y = clampVal(desiredY, 0.0f, static_cast<float>(m_maxBoundY));
}

SDL_Rect Camera::worldToScreen(const RectF& worldRect) const {
    return SDL_Rect{
        static_cast<int>(std::round(worldRect.x - m_x)),
        static_cast<int>(std::round(worldRect.y - m_y)),
        static_cast<int>(std::round(worldRect.w)),
        static_cast<int>(std::round(worldRect.h))
    };
}

SDL_Point Camera::worldToScreen(float worldX, float worldY) const {
    return SDL_Point{
        static_cast<int>(std::round(worldX - m_x)),
        static_cast<int>(std::round(worldY - m_y))
    };
}

bool Camera::isVisible(const RectF& worldRect) const {
    return (worldRect.x + worldRect.w >= m_x &&
            worldRect.x <= m_x + m_screenWidth &&
            worldRect.y + worldRect.h >= m_y &&
            worldRect.y <= m_y + m_screenHeight);
}
