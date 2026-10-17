#pragma once

#include "Common.h"

class Camera {
public:
    Camera(int screenWidth, int screenHeight);

    void setLevelBounds(int levelWidthInPixels, int levelHeightInPixels);
    void update(float targetCenterX, float targetCenterY);

    float getX() const { return m_x; }
    float getY() const { return m_y; }

    SDL_Rect worldToScreen(const RectF& worldRect) const;
    SDL_Point worldToScreen(float worldX, float worldY) const;
    bool isVisible(const RectF& worldRect) const;

private:
    float m_x{0.0f};
    float m_y{0.0f};
    int m_screenWidth;
    int m_screenHeight;
    int m_maxBoundX{0};
    int m_maxBoundY{0};
};
