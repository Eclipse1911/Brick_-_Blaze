#pragma once

#include "Common.h"

#if defined(HAS_REAL_SDL)
  #if defined(__has_include)
    #if __has_include(<SDL2/SDL_image.h>)
      #define HAS_SDL_IMAGE 1
      #include <SDL2/SDL_image.h>
    #elif __has_include(<SDL_image.h>)
      #define HAS_SDL_IMAGE 1
      #include <SDL_image.h>
    #endif
    #if __has_include(<SDL2/SDL_ttf.h>)
      #define HAS_SDL_TTF 1
      #include <SDL2/SDL_ttf.h>
    #elif __has_include(<SDL_ttf.h>)
      #define HAS_SDL_TTF 1
      #include <SDL_ttf.h>
    #endif
  #endif
#endif

#ifndef HAS_SDL_IMAGE
#define IMG_INIT_PNG 0x00000002
inline int IMG_Init(int) { return 0; }
inline void IMG_Quit() {}
inline SDL_Surface* IMG_Load(const char*) { return nullptr; }
inline const char* IMG_GetError() { return "SDL_image not installed (using built-in procedural pixel assets)"; }
#endif

#ifndef HAS_SDL_TTF
struct TTF_Font;
inline int TTF_Init() { return -1; }
inline void TTF_Quit() {}
inline TTF_Font* TTF_OpenFont(const char*, int) { return nullptr; }
inline void TTF_CloseFont(TTF_Font*) {}
inline SDL_Surface* TTF_RenderUTF8_Blended(TTF_Font*, const char*, SDL_Color) { return nullptr; }
inline const char* TTF_GetError() { return "SDL_ttf not installed (using built-in pixel typography engine)"; }
#endif

#include <unordered_map>
#include <string>

class AssetManager {
public:
    AssetManager(SDL_Renderer* renderer);
    ~AssetManager();

    bool init();
    void cleanup();

    // Texture management
    SDL_Texture* loadTexture(const std::string& id, const std::string& filePath);
    SDL_Texture* getTexture(const std::string& id);
    void registerTexture(const std::string& id, SDL_Texture* texture);

    // Font and text rendering
    bool loadFont(const std::string& fontPath, int ptSize);
    void renderText(const std::string& text, int x, int y, SDL_Color color, int scale = 2);

    // Procedural generation fallback: creates all game sprites if no assets exist on disk
    void generateProceduralAssets();

private:
    SDL_Renderer* m_renderer{nullptr};
    TTF_Font* m_font{nullptr};
    std::unordered_map<std::string, SDL_Texture*> m_textures;

    // Built-in 8x8 bitmap font fallback to guarantee zero dependency crashes
    void renderBitmapChar(char c, int x, int y, SDL_Color color, int scale);
};
