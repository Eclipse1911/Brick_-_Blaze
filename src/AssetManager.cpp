#if __has_include("../include/AssetManager.h")
#include "../include/AssetManager.h"
#else
#include "AssetManager.h"
#endif
#include <iostream>
#include <array>

// 8x8 Minimalist Pixel Font Table for printable ASCII 32 (' ') through 126 ('~')
// Each byte represents a row of 8 horizontal pixels (MSB is leftmost)
static const uint8_t BITMAP_FONT[95][8] = {
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, // 32 ' '
    {0x18,0x18,0x18,0x18,0x18,0x00,0x18,0x00}, // 33 '!'
    {0x66,0x66,0x24,0x00,0x00,0x00,0x00,0x00}, // 34 '"'
    {0x6C,0x6C,0xFE,0x6C,0xFE,0x6C,0x6C,0x00}, // 35 '#'
    {0x18,0x7E,0xC0,0x7C,0x06,0xFC,0x18,0x00}, // 36 '$'
    {0x00,0xC6,0xCC,0x18,0x30,0x66,0xC6,0x00}, // 37 '%'
    {0x38,0x6C,0x38,0x76,0xDC,0xCC,0x76,0x00}, // 38 '&'
    {0x30,0x30,0x60,0x00,0x00,0x00,0x00,0x00}, // 39 '\''
    {0x0C,0x18,0x30,0x30,0x30,0x18,0x0C,0x00}, // 40 '('
    {0x30,0x18,0x0C,0x0C,0x0C,0x18,0x30,0x00}, // 41 ')'
    {0x00,0x66,0x3C,0xFF,0x3C,0x66,0x00,0x00}, // 42 '*'
    {0x00,0x18,0x18,0x7E,0x18,0x18,0x00,0x00}, // 43 '+'
    {0x00,0x00,0x00,0x00,0x18,0x18,0x30,0x00}, // 44 ','
    {0x00,0x00,0x00,0x7E,0x00,0x00,0x00,0x00}, // 45 '-'
    {0x00,0x00,0x00,0x00,0x00,0x18,0x18,0x00}, // 46 '.'
    {0x06,0x0C,0x18,0x30,0x60,0xC0,0x80,0x00}, // 47 '/'
    {0x3C,0x66,0xC3,0xDB,0xDB,0xC3,0x66,0x3C}, // 48 '0'
    {0x18,0x38,0x18,0x18,0x18,0x18,0x7E,0x00}, // 49 '1'
    {0x7C,0xC6,0x0E,0x1C,0x38,0x70,0xFE,0x00}, // 50 '2'
    {0x7C,0xC6,0x0E,0x3C,0x0E,0xC6,0x7C,0x00}, // 51 '3'
    {0x1C,0x3C,0x6C,0xCC,0xFE,0x0C,0x1E,0x00}, // 52 '4'
    {0xFE,0xC0,0xFC,0x06,0x06,0xC6,0x7C,0x00}, // 53 '5'
    {0x38,0x60,0xC0,0xFC,0xC6,0xC6,0x7C,0x00}, // 54 '6'
    {0xFE,0xC6,0x0C,0x18,0x30,0x30,0x30,0x00}, // 55 '7'
    {0x7C,0xC6,0xC6,0x7C,0xC6,0xC6,0x7C,0x00}, // 56 '8'
    {0x7C,0xC6,0xC6,0x7E,0x06,0x0C,0x78,0x00}, // 57 '9'
    {0x00,0x18,0x18,0x00,0x18,0x18,0x00,0x00}, // 58 ':'
    {0x00,0x18,0x18,0x00,0x18,0x18,0x30,0x00}, // 59 ';'
    {0x06,0x18,0x60,0xC0,0x60,0x18,0x06,0x00}, // 60 '<'
    {0x00,0x7E,0x00,0x7E,0x00,0x00,0x00,0x00}, // 61 '='
    {0x60,0x18,0x06,0x03,0x06,0x18,0x60,0x00}, // 62 '>'
    {0x7C,0xC6,0x0C,0x18,0x18,0x00,0x18,0x00}, // 63 '?'
    {0x7C,0xC6,0xDE,0xD6,0xD6,0xC0,0x7C,0x00}, // 64 '@'
    {0x38,0x6C,0xC6,0xFE,0xC6,0xC6,0xC6,0x00}, // 65 'A'
    {0xFC,0x66,0x66,0x7C,0x66,0x66,0xFC,0x00}, // 66 'B'
    {0x3C,0x66,0xC0,0xC0,0xC0,0x66,0x3C,0x00}, // 67 'C'
    {0xF8,0x6C,0x66,0x66,0x66,0x6C,0xF8,0x00}, // 68 'D'
    {0xFE,0x62,0x68,0x78,0x68,0x62,0xFE,0x00}, // 69 'E'
    {0xFE,0x62,0x68,0x78,0x68,0x60,0xF0,0x00}, // 70 'F'
    {0x3C,0x66,0xC0,0xC0,0xCE,0x66,0x3E,0x00}, // 71 'G'
    {0xC6,0xC6,0xC6,0xFE,0xC6,0xC6,0xC6,0x00}, // 72 'H'
    {0x3C,0x18,0x18,0x18,0x18,0x18,0x3C,0x00}, // 73 'I'
    {0x1E,0x0C,0x0C,0x0C,0xCC,0xCC,0x78,0x00}, // 74 'J'
    {0xE6,0x66,0x6C,0x78,0x6C,0x66,0xE6,0x00}, // 75 'K'
    {0xF0,0x60,0x60,0x60,0x62,0x66,0xFE,0x00}, // 76 'L'
    {0xC6,0xEE,0xFE,0xD6,0xC6,0xC6,0xC6,0x00}, // 77 'M'
    {0xC6,0xE6,0xF6,0xDE,0xCE,0xC6,0xC6,0x00}, // 78 'N'
    {0x7C,0xC6,0xC6,0xC6,0xC6,0xC6,0x7C,0x00}, // 79 'O'
    {0xFC,0x66,0x66,0x7C,0x60,0x60,0xF0,0x00}, // 80 'P'
    {0x7C,0xC6,0xC6,0xC6,0xD6,0xCE,0x7C,0x06}, // 81 'Q'
    {0xFC,0x66,0x66,0x7C,0x6C,0x66,0xE6,0x00}, // 82 'R'
    {0x7C,0xC6,0x60,0x38,0x0C,0xC6,0x7C,0x00}, // 83 'S'
    {0x7E,0x18,0x18,0x18,0x18,0x18,0x3C,0x00}, // 84 'T'
    {0xC6,0xC6,0xC6,0xC6,0xC6,0xC6,0x7C,0x00}, // 85 'U'
    {0xC6,0xC6,0xC6,0xC6,0x6C,0x38,0x10,0x00}, // 86 'V'
    {0xC6,0xC6,0xD6,0xFE,0xEE,0xC6,0xC6,0x00}, // 87 'W'
    {0xC6,0x6C,0x38,0x10,0x38,0x6C,0xC6,0x00}, // 88 'X'
    {0x66,0x66,0x66,0x3C,0x18,0x18,0x3C,0x00}, // 89 'Y'
    {0xFE,0x86,0x0C,0x18,0x30,0x61,0xFE,0x00}, // 90 'Z'
    {0x3C,0x30,0x30,0x30,0x30,0x30,0x3C,0x00}, // 91 '['
    {0xC0,0x60,0x30,0x18,0x0C,0x06,0x02,0x00}, // 92 '\'
    {0x3C,0x0C,0x0C,0x0C,0x0C,0x0C,0x3C,0x00}, // 93 ']'
    {0x10,0x38,0x6C,0xC6,0x00,0x00,0x00,0x00}, // 94 '^'
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xFF}, // 95 '_'
    {0x30,0x18,0x0C,0x00,0x00,0x00,0x00,0x00}, // 96 '`'
    {0x00,0x00,0x78,0x0C,0x7C,0xCC,0x76,0x00}, // 97 'a'
    {0xE0,0x60,0x7C,0x66,0x66,0x66,0x7C,0x00}, // 98 'b'
    {0x00,0x00,0x7C,0xC6,0xC0,0xC6,0x7C,0x00}, // 99 'c'
    {0x1C,0x0C,0x7C,0xCC,0xCC,0xCC,0x76,0x00}, // 100 'd'
    {0x00,0x00,0x7C,0xC6,0xFE,0xC0,0x7C,0x00}, // 101 'e'
    {0x1C,0x36,0x30,0x7C,0x30,0x30,0x78,0x00}, // 102 'f'
    {0x00,0x00,0x76,0xCC,0xCC,0x7C,0x0C,0xF8}, // 103 'g'
    {0xE0,0x60,0x6C,0x76,0x66,0x66,0xE6,0x00}, // 104 'h'
    {0x18,0x00,0x38,0x18,0x18,0x18,0x3C,0x00}, // 105 'i'
    {0x06,0x00,0x0E,0x06,0x06,0x66,0x66,0x3C}, // 106 'j'
    {0xE0,0x60,0x66,0x6C,0x78,0x6C,0xE6,0x00}, // 107 'k'
    {0x38,0x18,0x18,0x18,0x18,0x18,0x3C,0x00}, // 108 'l'
    {0x00,0x00,0xEC,0xFE,0xD6,0xD6,0xD6,0x00}, // 109 'm'
    {0x00,0x00,0xDC,0x66,0x66,0x66,0x66,0x00}, // 110 'n'
    {0x00,0x00,0x7C,0xC6,0xC6,0xC6,0x7C,0x00}, // 111 'o'
    {0x00,0x00,0xDC,0x66,0x66,0x7C,0x60,0xF0}, // 112 'p'
    {0x00,0x00,0x76,0xCC,0xCC,0x7C,0x0C,0x1E}, // 113 'q'
    {0x00,0x00,0xDC,0x76,0x60,0x60,0xF0,0x00}, // 114 'r'
    {0x00,0x00,0x7C,0xC0,0x7C,0x06,0xFC,0x00}, // 115 's'
    {0x30,0x30,0xFC,0x30,0x30,0x34,0x18,0x00}, // 116 't'
    {0x00,0x00,0xCC,0xCC,0xCC,0xCC,0x76,0x00}, // 117 'u'
    {0x00,0x00,0xC6,0xC6,0x6C,0x38,0x10,0x00}, // 118 'v'
    {0x00,0x00,0xC6,0xD6,0xFE,0xFE,0x6C,0x00}, // 119 'w'
    {0x00,0x00,0xC6,0x6C,0x38,0x6C,0xC6,0x00}, // 120 'x'
    {0x00,0x00,0xC6,0xC6,0x7E,0x06,0x0C,0xF8}, // 121 'y'
    {0x00,0x00,0xFE,0x8C,0x18,0x32,0xFE,0x00}, // 122 'z'
    {0x0E,0x18,0x18,0x70,0x18,0x18,0x0E,0x00}, // 123 '{'
    {0x18,0x18,0x18,0x18,0x18,0x18,0x18,0x00}, // 124 '|'
    {0x70,0x18,0x18,0x0E,0x18,0x18,0x70,0x00}, // 125 '}'
    {0x76,0xDC,0x00,0x00,0x00,0x00,0x00,0x00}  // 126 '~'
};

AssetManager::AssetManager(SDL_Renderer* renderer)
    : m_renderer(renderer) {}

AssetManager::~AssetManager() {
    cleanup();
}

bool AssetManager::init() {
    int imgFlags = IMG_INIT_PNG;
    if (!(IMG_Init(imgFlags) & imgFlags)) {
        std::cerr << "[AssetManager] Note: SDL_image init warning: " << IMG_GetError() << "\n";
    }

    if (TTF_Init() == -1) {
        std::cerr << "[AssetManager] Note: SDL_ttf init warning: " << TTF_GetError() << "\n";
    }

    // Always synthesize high-quality procedural pixel assets so game runs out-of-the-box
    generateProceduralAssets();
    return true;
}

void AssetManager::cleanup() {
    for (auto& pair : m_textures) {
        if (pair.second) {
            SDL_DestroyTexture(pair.second);
        }
    }
    m_textures.clear();

    if (m_font) {
        TTF_CloseFont(m_font);
        m_font = nullptr;
    }
}

SDL_Texture* AssetManager::loadTexture(const std::string& id, const std::string& filePath) {
    auto it = m_textures.find(id);
    if (it != m_textures.end()) {
        return it->second;
    }

    SDL_Surface* surface = IMG_Load(filePath.c_str());
    if (!surface) {
        std::cerr << "[AssetManager] Note: Could not load texture from " << filePath 
                  << " (" << IMG_GetError() << "). Using procedural texture.\n";
        return getTexture(id);
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);
    SDL_FreeSurface(surface);

    if (texture) {
        m_textures[id] = texture;
    }
    return texture;
}

SDL_Texture* AssetManager::getTexture(const std::string& id) {
    auto it = m_textures.find(id);
    if (it != m_textures.end()) {
        return it->second;
    }
    return nullptr;
}

void AssetManager::registerTexture(const std::string& id, SDL_Texture* texture) {
    if (m_textures.count(id) && m_textures[id] != texture) {
        SDL_DestroyTexture(m_textures[id]);
    }
    m_textures[id] = texture;
}

bool AssetManager::loadFont(const std::string& fontPath, int ptSize) {
    if (m_font) {
        TTF_CloseFont(m_font);
        m_font = nullptr;
    }
    m_font = TTF_OpenFont(fontPath.c_str(), ptSize);
    return (m_font != nullptr);
}

void AssetManager::renderBitmapChar(char c, int x, int y, SDL_Color color, int scale) {
    if (c < 32 || c > 126) return;
    int index = c - 32;

    SDL_SetRenderDrawColor(m_renderer, color.r, color.g, color.b, color.a);
    for (int row = 0; row < 8; ++row) {
        uint8_t rowByte = BITMAP_FONT[index][row];
        for (int col = 0; col < 8; ++col) {
            if ((rowByte >> (7 - col)) & 1) {
                SDL_Rect r{ x + col * scale, y + row * scale, scale, scale };
                SDL_RenderFillRect(m_renderer, &r);
            }
        }
    }
}

void AssetManager::renderText(const std::string& text, int x, int y, SDL_Color color, int scale) {
    if (m_font) {
        SDL_Surface* surface = TTF_RenderUTF8_Blended(m_font, text.c_str(), color);
        if (surface) {
            SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);
            SDL_Rect dst{ x, y, surface->w, surface->h };
            SDL_RenderCopy(m_renderer, texture, nullptr, &dst);
            SDL_DestroyTexture(texture);
            SDL_FreeSurface(surface);
            return;
        }
    }

    // High quality fallback: Crisp built-in bitmap font
    int curX = x;
    int curY = y;
    int charWidth = 8 * scale;
    int charHeight = 9 * scale;

    for (char ch : text) {
        if (ch == '\n') {
            curX = x;
            curY += charHeight;
            continue;
        }
        renderBitmapChar(ch, curX, curY, color, scale);
        curX += charWidth;
    }
}

// Procedural texture creation helper
static SDL_Texture* createProceduralTexture(SDL_Renderer* renderer, int width, int height) {
    SDL_Texture* tex = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_TARGET,
        width,
        height
    );
    if (tex) {
        SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    }
    return tex;
}

void AssetManager::generateProceduralAssets() {
    SDL_Texture* prevTarget = SDL_GetRenderTarget(m_renderer);

    // 1. Brick Tile (32x32)
    {
        SDL_Texture* tex = createProceduralTexture(m_renderer, 32, 32);
        SDL_SetRenderTarget(m_renderer, tex);
        SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 0);
        SDL_RenderClear(m_renderer);

        // Base brick red-brown
        SDL_Rect base{ 0, 0, 32, 32 };
        SDL_SetRenderDrawColor(m_renderer, 160, 60, 40, 255);
        SDL_RenderFillRect(m_renderer, &base);

        // Mortar lines (dark grey)
        SDL_SetRenderDrawColor(m_renderer, 55, 30, 25, 255);
        SDL_RenderDrawLine(m_renderer, 0, 0, 31, 0);
        SDL_RenderDrawLine(m_renderer, 0, 16, 31, 16);
        SDL_RenderDrawLine(m_renderer, 0, 31, 31, 31);
        SDL_RenderDrawLine(m_renderer, 15, 0, 15, 16);
        SDL_RenderDrawLine(m_renderer, 0, 16, 0, 31);
        SDL_RenderDrawLine(m_renderer, 31, 16, 31, 31);

        // Top brick highlights
        SDL_SetRenderDrawColor(m_renderer, 200, 95, 75, 255);
        SDL_RenderDrawLine(m_renderer, 1, 1, 14, 1);
        SDL_RenderDrawLine(m_renderer, 17, 1, 30, 1);
        SDL_RenderDrawLine(m_renderer, 1, 17, 30, 17);

        registerTexture("tile_brick", tex);
    }

    // 2. Gem Tile (32x32) - Sparkling Sapphire Blue Gem
    {
        SDL_Texture* tex = createProceduralTexture(m_renderer, 32, 32);
        SDL_SetRenderTarget(m_renderer, tex);
        SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 0);
        SDL_RenderClear(m_renderer);

        // Gem body (faceted diamond)
        SDL_Rect gemCore{ 8, 8, 16, 16 };
        SDL_SetRenderDrawColor(m_renderer, 20, 140, 240, 255);
        SDL_RenderFillRect(m_renderer, &gemCore);

        // Gem top facet
        SDL_Rect gemTop{ 11, 4, 10, 4 };
        SDL_SetRenderDrawColor(m_renderer, 90, 200, 255, 255);
        SDL_RenderFillRect(m_renderer, &gemTop);

        // Gem bottom facet
        SDL_Rect gemBot{ 11, 24, 10, 4 };
        SDL_SetRenderDrawColor(m_renderer, 10, 80, 180, 255);
        SDL_RenderFillRect(m_renderer, &gemBot);

        // Shiny specular reflection
        SDL_Rect shine{ 10, 8, 4, 4 };
        SDL_SetRenderDrawColor(m_renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(m_renderer, &shine);

        registerTexture("tile_gem", tex);
    }

    // 3. Trophy Tile (32x32) - Golden Goblet / Chalice
    {
        SDL_Texture* tex = createProceduralTexture(m_renderer, 32, 32);
        SDL_SetRenderTarget(m_renderer, tex);
        SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 0);
        SDL_RenderClear(m_renderer);

        // Cup bowl (Gold)
        SDL_Rect bowl{ 7, 5, 18, 11 };
        SDL_SetRenderDrawColor(m_renderer, 255, 205, 30, 255);
        SDL_RenderFillRect(m_renderer, &bowl);

        // Cup stem
        SDL_Rect stem{ 13, 16, 6, 8 };
        SDL_SetRenderDrawColor(m_renderer, 215, 160, 20, 255);
        SDL_RenderFillRect(m_renderer, &stem);

        // Cup base
        SDL_Rect base{ 9, 24, 14, 5 };
        SDL_SetRenderDrawColor(m_renderer, 240, 180, 25, 255);
        SDL_RenderFillRect(m_renderer, &base);

        // Red ruby jewel in bowl center
        SDL_Rect jewel{ 14, 9, 4, 4 };
        SDL_SetRenderDrawColor(m_renderer, 230, 30, 30, 255);
        SDL_RenderFillRect(m_renderer, &jewel);

        // Golden glint highlight
        SDL_Rect glint{ 9, 7, 3, 3 };
        SDL_SetRenderDrawColor(m_renderer, 255, 255, 220, 255);
        SDL_RenderFillRect(m_renderer, &glint);

        registerTexture("tile_trophy", tex);
    }

    // 4. Door Tile (32x32) - Closed & Open
    {
        // Closed Door
        SDL_Texture* texClosed = createProceduralTexture(m_renderer, 32, 32);
        SDL_SetRenderTarget(m_renderer, texClosed);
        SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 0);
        SDL_RenderClear(m_renderer);

        // Stone frame
        SDL_Rect frame{ 2, 2, 28, 30 };
        SDL_SetRenderDrawColor(m_renderer, 90, 95, 105, 255);
        SDL_RenderFillRect(m_renderer, &frame);

        // Wood door
        SDL_Rect wood{ 5, 5, 22, 27 };
        SDL_SetRenderDrawColor(m_renderer, 130, 75, 40, 255);
        SDL_RenderFillRect(m_renderer, &wood);

        // Iron bands
        SDL_Rect band1{ 5, 10, 22, 3 };
        SDL_Rect band2{ 5, 22, 22, 3 };
        SDL_SetRenderDrawColor(m_renderer, 60, 60, 70, 255);
        SDL_RenderFillRect(m_renderer, &band1);
        SDL_RenderFillRect(m_renderer, &band2);

        // Keyhole
        SDL_Rect keyhole{ 20, 16, 3, 4 };
        SDL_SetRenderDrawColor(m_renderer, 240, 200, 40, 255);
        SDL_RenderFillRect(m_renderer, &keyhole);

        registerTexture("tile_door_closed", texClosed);

        // Open Door
        SDL_Texture* texOpen = createProceduralTexture(m_renderer, 32, 32);
        SDL_SetRenderTarget(m_renderer, texOpen);
        SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 0);
        SDL_RenderClear(m_renderer);

        SDL_RenderFillRect(m_renderer, &frame);
        // Dark interior portal with glowing light
        SDL_Rect portal{ 5, 5, 22, 27 };
        SDL_SetRenderDrawColor(m_renderer, 20, 20, 35, 255);
        SDL_RenderFillRect(m_renderer, &portal);
        SDL_Rect glow{ 9, 9, 14, 18 };
        SDL_SetRenderDrawColor(m_renderer, 70, 180, 240, 200);
        SDL_RenderFillRect(m_renderer, &glow);

        registerTexture("tile_door_open", texOpen);
    }

    // 5. Fire Hazard (32x32)
    {
        SDL_Texture* tex = createProceduralTexture(m_renderer, 32, 32);
        SDL_SetRenderTarget(m_renderer, tex);
        SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 0);
        SDL_RenderClear(m_renderer);

        // Fire base
        SDL_Rect fBase{ 4, 18, 24, 14 };
        SDL_SetRenderDrawColor(m_renderer, 220, 50, 15, 255);
        SDL_RenderFillRect(m_renderer, &fBase);

        // Fire mid flames
        SDL_Rect fMid1{ 8, 10, 6, 12 };
        SDL_Rect fMid2{ 18, 8, 6, 14 };
        SDL_SetRenderDrawColor(m_renderer, 255, 130, 20, 255);
        SDL_RenderFillRect(m_renderer, &fMid1);
        SDL_RenderFillRect(m_renderer, &fMid2);

        // Fire bright tip & core
        SDL_Rect fCore{ 11, 14, 10, 10 };
        SDL_Rect fTip{ 12, 4, 5, 8 };
        SDL_SetRenderDrawColor(m_renderer, 255, 230, 60, 255);
        SDL_RenderFillRect(m_renderer, &fCore);
        SDL_RenderFillRect(m_renderer, &fTip);

        registerTexture("tile_fire", tex);
    }

    // 6. Water Hazard (32x32)
    {
        SDL_Texture* tex = createProceduralTexture(m_renderer, 32, 32);
        SDL_SetRenderTarget(m_renderer, tex);
        SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 0);
        SDL_RenderClear(m_renderer);

        // Deep water pool
        SDL_Rect wBase{ 0, 8, 32, 24 };
        SDL_SetRenderDrawColor(m_renderer, 25, 75, 175, 220);
        SDL_RenderFillRect(m_renderer, &wBase);

        // Wave crests
        SDL_Rect wWave1{ 2, 4, 12, 5 };
        SDL_Rect wWave2{ 18, 4, 12, 5 };
        SDL_SetRenderDrawColor(m_renderer, 90, 190, 255, 240);
        SDL_RenderFillRect(m_renderer, &wWave1);
        SDL_RenderFillRect(m_renderer, &wWave2);

        // Foam tips
        SDL_Rect wFoam{ 6, 3, 6, 2 };
        SDL_SetRenderDrawColor(m_renderer, 230, 245, 255, 255);
        SDL_RenderFillRect(m_renderer, &wFoam);

        registerTexture("tile_water", tex);
    }

    // 7. Spike Hazard (32x32)
    {
        SDL_Texture* tex = createProceduralTexture(m_renderer, 32, 32);
        SDL_SetRenderTarget(m_renderer, tex);
        SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 0);
        SDL_RenderClear(m_renderer);

        // Base bar
        SDL_Rect sBase{ 0, 28, 32, 4 };
        SDL_SetRenderDrawColor(m_renderer, 80, 80, 85, 255);
        SDL_RenderFillRect(m_renderer, &sBase);

        // 3 Sharp metallic spikes
        for (int i = 0; i < 3; ++i) {
            int cx = 5 + i * 10;
            SDL_Rect s1{ cx, 20, 8, 8 };
            SDL_Rect s2{ cx + 2, 12, 4, 8 };
            SDL_Rect s3{ cx + 3, 6, 2, 6 };
            SDL_SetRenderDrawColor(m_renderer, 150, 155, 165, 255);
            SDL_RenderFillRect(m_renderer, &s1);
            SDL_RenderFillRect(m_renderer, &s2);
            SDL_SetRenderDrawColor(m_renderer, 220, 225, 235, 255);
            SDL_RenderFillRect(m_renderer, &s3);
        }

        registerTexture("tile_spike", tex);
    }

    // 8. Jetpack Fuel Pickup (32x32)
    {
        SDL_Texture* tex = createProceduralTexture(m_renderer, 32, 32);
        SDL_SetRenderTarget(m_renderer, tex);
        SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 0);
        SDL_RenderClear(m_renderer);

        // Canister cylinder
        SDL_Rect can{ 9, 7, 14, 20 };
        SDL_SetRenderDrawColor(m_renderer, 220, 30, 40, 255);
        SDL_RenderFillRect(m_renderer, &can);

        // Metallic cap and nozzle
        SDL_Rect cap{ 11, 3, 10, 4 };
        SDL_SetRenderDrawColor(m_renderer, 180, 180, 190, 255);
        SDL_RenderFillRect(m_renderer, &cap);

        // Lightning bolt icon (fuel/thrust energy)
        SDL_Rect bolt1{ 15, 10, 5, 6 };
        SDL_Rect bolt2{ 12, 14, 6, 5 };
        SDL_SetRenderDrawColor(m_renderer, 255, 240, 50, 255);
        SDL_RenderFillRect(m_renderer, &bolt1);
        SDL_RenderFillRect(m_renderer, &bolt2);

        registerTexture("tile_jetpack", tex);
    }

    // 9. Enemy Sprite (32x32) - Patrolling Mechanoid / Guardian Drone
    {
        SDL_Texture* tex = createProceduralTexture(m_renderer, 32, 32);
        SDL_SetRenderTarget(m_renderer, tex);
        SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 0);
        SDL_RenderClear(m_renderer);

        // Body
        SDL_Rect body{ 5, 8, 22, 18 };
        SDL_SetRenderDrawColor(m_renderer, 95, 60, 125, 255);
        SDL_RenderFillRect(m_renderer, &body);

        // Armor plating
        SDL_Rect plate{ 8, 6, 16, 4 };
        SDL_SetRenderDrawColor(m_renderer, 130, 90, 170, 255);
        SDL_RenderFillRect(m_renderer, &plate);

        // Glowing red visor / eye
        SDL_Rect visor{ 8, 12, 16, 4 };
        SDL_SetRenderDrawColor(m_renderer, 255, 30, 40, 255);
        SDL_RenderFillRect(m_renderer, &visor);

        // Wheels / Treads
        SDL_Rect treadL{ 4, 26, 8, 5 };
        SDL_Rect treadR{ 20, 26, 8, 5 };
        SDL_SetRenderDrawColor(m_renderer, 45, 45, 55, 255);
        SDL_RenderFillRect(m_renderer, &treadL);
        SDL_RenderFillRect(m_renderer, &treadR);

        registerTexture("enemy_idle", tex);
    }

    // 10. NPC Sprite (32x32) - Wise Traveling Scholar / Scout
    {
        SDL_Texture* tex = createProceduralTexture(m_renderer, 32, 32);
        SDL_SetRenderTarget(m_renderer, tex);
        SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 0);
        SDL_RenderClear(m_renderer);

        // Hat / Hood (Emerald Green)
        SDL_Rect hat{ 8, 3, 16, 7 };
        SDL_SetRenderDrawColor(m_renderer, 30, 135, 70, 255);
        SDL_RenderFillRect(m_renderer, &hat);

        // Face
        SDL_Rect face{ 10, 10, 12, 7 };
        SDL_SetRenderDrawColor(m_renderer, 255, 215, 175, 255);
        SDL_RenderFillRect(m_renderer, &face);

        // Beard
        SDL_Rect beard{ 10, 14, 12, 5 };
        SDL_SetRenderDrawColor(m_renderer, 220, 220, 225, 255);
        SDL_RenderFillRect(m_renderer, &beard);

        // Coat / Tunic
        SDL_Rect coat{ 8, 18, 16, 11 };
        SDL_SetRenderDrawColor(m_renderer, 40, 110, 180, 255);
        SDL_RenderFillRect(m_renderer, &coat);

        // Staff in hand
        SDL_Rect staff{ 26, 5, 3, 24 };
        SDL_SetRenderDrawColor(m_renderer, 150, 95, 45, 255);
        SDL_RenderFillRect(m_renderer, &staff);

        registerTexture("npc_idle", tex);
    }

    // 11. Player Sprite Sheet (4 frames: 0: Idle, 1: Run 1, 2: Run 2, 3: Jump) - Total size 128x32
    {
        SDL_Texture* tex = createProceduralTexture(m_renderer, 128, 32);
        SDL_SetRenderTarget(m_renderer, tex);
        SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 0);
        SDL_RenderClear(m_renderer);

        for (int frame = 0; frame < 4; ++frame) {
            int ox = frame * 32;

            // Red explorer baseball cap
            SDL_Rect cap{ ox + 9, 3, 14, 6 };
            SDL_Rect visor{ ox + 18, 7, 7, 3 };
            SDL_SetRenderDrawColor(m_renderer, 225, 35, 35, 255);
            SDL_RenderFillRect(m_renderer, &cap);
            SDL_RenderFillRect(m_renderer, &visor);

            // Explorer face
            SDL_Rect face{ ox + 10, 9, 11, 7 };
            SDL_SetRenderDrawColor(m_renderer, 255, 215, 175, 255);
            SDL_RenderFillRect(m_renderer, &face);

            // Blue adventuring shirt & jetpack on back
            SDL_Rect shirt{ ox + 9, 16, 13, 8 };
            SDL_SetRenderDrawColor(m_renderer, 30, 90, 210, 255);
            SDL_RenderFillRect(m_renderer, &shirt);

            // Jetpack cylinder on back
            SDL_Rect pack{ ox + 4, 15, 5, 10 };
            SDL_SetRenderDrawColor(m_renderer, 190, 190, 200, 255);
            SDL_RenderFillRect(m_renderer, &pack);

            // Legs depending on frame
            if (frame == 0) { // Idle
                SDL_Rect legL{ ox + 10, 24, 4, 7 };
                SDL_Rect legR{ ox + 17, 24, 4, 7 };
                SDL_SetRenderDrawColor(m_renderer, 45, 50, 60, 255);
                SDL_RenderFillRect(m_renderer, &legL);
                SDL_RenderFillRect(m_renderer, &legR);
            } else if (frame == 1) { // Run 1
                SDL_Rect legL{ ox + 7, 24, 5, 6 };
                SDL_Rect legR{ ox + 19, 23, 5, 5 };
                SDL_SetRenderDrawColor(m_renderer, 45, 50, 60, 255);
                SDL_RenderFillRect(m_renderer, &legL);
                SDL_RenderFillRect(m_renderer, &legR);
            } else if (frame == 2) { // Run 2
                SDL_Rect legL{ ox + 18, 24, 5, 6 };
                SDL_Rect legR{ ox + 8, 23, 5, 5 };
                SDL_SetRenderDrawColor(m_renderer, 45, 50, 60, 255);
                SDL_RenderFillRect(m_renderer, &legL);
                SDL_RenderFillRect(m_renderer, &legR);
            } else { // Jump
                SDL_Rect legL{ ox + 8, 23, 4, 5 };
                SDL_Rect legR{ ox + 18, 23, 4, 5 };
                SDL_SetRenderDrawColor(m_renderer, 45, 50, 60, 255);
                SDL_RenderFillRect(m_renderer, &legL);
                SDL_RenderFillRect(m_renderer, &legR);

                // Jet flame under pack when jumping/flying
                SDL_Rect flame{ ox + 4, 25, 5, 6 };
                SDL_SetRenderDrawColor(m_renderer, 255, 140, 20, 255);
                SDL_RenderFillRect(m_renderer, &flame);
            }
        }

        registerTexture("player_sheet", tex);
    }

    // Restore original render target
    SDL_SetRenderTarget(m_renderer, prevTarget);
}
