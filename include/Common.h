#pragma once

#ifndef _INC_CRTDBG
#define _INC_CRTDBG
#endif

#include <cmath>
#include <cstdint>

// Check if SDL2 headers exist in the include search paths
#if defined(__has_include)
  #if __has_include(<SDL2/SDL.h>)
    #define HAS_REAL_SDL 1
    #include <SDL2/SDL.h>
  #elif __has_include(<SDL.h>)
    #define HAS_REAL_SDL 1
    #include <SDL.h>
  #endif
#endif

#ifndef HAS_REAL_SDL
// Self-contained SDL2 API & type definitions fallback:
// Enables full IDE static analysis, syntax highlighting, and code navigation
// even before external SDL2 development libraries are installed on the system.

typedef uint8_t Uint8;
typedef uint32_t Uint32;
typedef uint64_t Uint64;
typedef int32_t Sint32;

struct SDL_Rect {
    int x;
    int y;
    int w;
    int h;
};

struct SDL_Point {
    int x;
    int y;
};

struct SDL_Color {
    Uint8 r;
    Uint8 g;
    Uint8 b;
    Uint8 a;
};

struct SDL_Window;
struct SDL_Renderer;
struct SDL_Texture;
struct SDL_Surface {
    int w{0};
    int h{0};
};
struct TTF_Font;

typedef int32_t SDL_Keycode;

enum SDL_Scancode {
    SDL_SCANCODE_UNKNOWN = 0,
    SDL_SCANCODE_A = 4,
    SDL_SCANCODE_D = 7,
    SDL_SCANCODE_E = 8,
    SDL_SCANCODE_Q = 20,
    SDL_SCANCODE_S = 22,
    SDL_SCANCODE_W = 26,
    SDL_SCANCODE_RETURN = 40,
    SDL_SCANCODE_ESCAPE = 41,
    SDL_SCANCODE_SPACE = 44,
    SDL_SCANCODE_RIGHT = 79,
    SDL_SCANCODE_LEFT = 80,
    SDL_SCANCODE_DOWN = 81,
    SDL_SCANCODE_UP = 82
};

enum {
    SDLK_UNKNOWN = 0,
    SDLK_RETURN = '\r',
    SDLK_ESCAPE = '\033',
    SDLK_SPACE = ' ',
    SDLK_q = 'q',
    SDLK_w = 'w',
    SDLK_a = 'a',
    SDLK_s = 's',
    SDLK_d = 'd',
    SDLK_e = 'e',
    SDLK_UP = 1073741906,
    SDLK_DOWN = 1073741905,
    SDLK_LEFT = 1073741904,
    SDLK_RIGHT = 1073741903
};

enum SDL_EventType {
    SDL_FIRSTEVENT = 0,
    SDL_QUIT = 0x100,
    SDL_KEYDOWN = 0x300,
    SDL_KEYUP = 0x301
};

struct SDL_Keysym {
    SDL_Scancode scancode;
    SDL_Keycode sym;
    uint16_t mod;
    uint32_t unused;
};

struct SDL_KeyboardEvent {
    uint32_t type;
    uint32_t timestamp;
    uint32_t windowID;
    uint8_t state;
    uint8_t repeat;
    uint8_t padding2;
    uint8_t padding3;
    SDL_Keysym keysym;
};

union SDL_Event {
    uint32_t type;
    SDL_KeyboardEvent key;
    uint8_t padding[56];
};

enum SDL_RendererFlip {
    SDL_FLIP_NONE = 0x00000000,
    SDL_FLIP_HORIZONTAL = 0x00000001,
    SDL_FLIP_VERTICAL = 0x00000002
};

enum SDL_BlendMode {
    SDL_BLENDMODE_NONE = 0x00000000,
    SDL_BLENDMODE_BLEND = 0x00000001
};

#define SDL_INIT_VIDEO 0x00000020u
#define SDL_INIT_TIMER 0x00000001u
#define SDL_WINDOWPOS_CENTERED 0x2FFF0000u
#define SDL_WINDOW_SHOWN 0x00000004u
#define SDL_RENDERER_ACCELERATED 0x00000002u
#define SDL_RENDERER_PRESENTVSYNC 0x00000004u
#define SDL_RENDERER_SOFTWARE 0x00000001u
#define SDL_PIXELFORMAT_RGBA8888 373694468u
#define SDL_TEXTUREACCESS_TARGET 2
#define IMG_INIT_PNG 0x00000002

int SDL_Init(uint32_t flags);
void SDL_Quit();
SDL_Window* SDL_CreateWindow(const char* title, int x, int y, int w, int h, uint32_t flags);
void SDL_DestroyWindow(SDL_Window* window);
SDL_Renderer* SDL_CreateRenderer(SDL_Window* window, int index, uint32_t flags);
void SDL_DestroyRenderer(SDL_Renderer* renderer);
SDL_Texture* SDL_CreateTexture(SDL_Renderer* renderer, uint32_t format, int access, int w, int h);
void SDL_DestroyTexture(SDL_Texture* texture);
SDL_Texture* SDL_CreateTextureFromSurface(SDL_Renderer* renderer, SDL_Surface* surface);
void SDL_FreeSurface(SDL_Surface* surface);
int SDL_SetRenderTarget(SDL_Renderer* renderer, SDL_Texture* texture);
SDL_Texture* SDL_GetRenderTarget(SDL_Renderer* renderer);
int SDL_SetTextureBlendMode(SDL_Texture* texture, SDL_BlendMode blendMode);
int SDL_SetRenderDrawBlendMode(SDL_Renderer* renderer, SDL_BlendMode blendMode);
int SDL_SetRenderDrawColor(SDL_Renderer* renderer, uint8_t r, uint8_t g, uint8_t b, uint8_t a);
int SDL_RenderClear(SDL_Renderer* renderer);
int SDL_RenderFillRect(SDL_Renderer* renderer, const SDL_Rect* rect);
int SDL_RenderDrawRect(SDL_Renderer* renderer, const SDL_Rect* rect);
int SDL_RenderDrawLine(SDL_Renderer* renderer, int x1, int y1, int x2, int y2);
int SDL_RenderCopy(SDL_Renderer* renderer, SDL_Texture* texture, const SDL_Rect* srcrect, const SDL_Rect* dstrect);
int SDL_RenderCopyEx(SDL_Renderer* renderer, SDL_Texture* texture, const SDL_Rect* srcrect, const SDL_Rect* dstrect, const double angle, const SDL_Point* center, const SDL_RendererFlip flip);
void SDL_RenderPresent(SDL_Renderer* renderer);
int SDL_PollEvent(SDL_Event* event);
const uint8_t* SDL_GetKeyboardState(int* numkeys);
uint32_t SDL_GetTicks();
uint64_t SDL_GetPerformanceCounter();
uint64_t SDL_GetPerformanceFrequency();
const char* SDL_GetError();

int IMG_Init(int flags);
void IMG_Quit();
SDL_Surface* IMG_Load(const char* file);
const char* IMG_GetError();

int TTF_Init();
void TTF_Quit();
TTF_Font* TTF_OpenFont(const char* file, int ptsize);
void TTF_CloseFont(TTF_Font* font);
SDL_Surface* TTF_RenderUTF8_Blended(TTF_Font* font, const char* text, SDL_Color fg);
const char* TTF_GetError();

#endif // HAS_REAL_SDL

// Portable clamp helper across C++11/14/17 compilers
template<typename T>
constexpr T clampVal(T v, T lo, T hi) {
    return (v < lo) ? lo : ((hi < v) ? hi : v);
}

// Screen & Game Configuration Constants
constexpr int SCREEN_WIDTH = 1024;
constexpr int SCREEN_HEIGHT = 640;
constexpr int TILE_SIZE = 32;
constexpr float TARGET_FPS = 60.0f;
constexpr float FIXED_TIMESTEP = 1.0f / TARGET_FPS;

// Physics Constants
constexpr float GRAVITY = 1200.0f;
constexpr float MAX_FALL_SPEED = 700.0f;
constexpr float PLAYER_MOVE_SPEED = 220.0f;
constexpr float PLAYER_JUMP_SPEED = -520.0f;
constexpr float PLAYER_JUMP_CUT_MULT = 0.5f; // When releasing jump early
constexpr float JETPACK_THRUST = -750.0f;
constexpr float JETPACK_MAX_FUEL = 100.0f;
constexpr float JETPACK_BURN_RATE = 28.0f;   // Fuel per second while active

// Axis-Aligned Bounding Box (AABB)
struct RectF {
    float x{0.0f};
    float y{0.0f};
    float w{0.0f};
    float h{0.0f};

    bool intersects(const RectF& other) const {
        return (x < other.x + other.w &&
                x + other.w > other.x &&
                y < other.y + other.h &&
                y + other.h > other.y);
    }

    SDL_Rect toSDLRect() const {
        return SDL_Rect{
            static_cast<int>(std::round(x)),
            static_cast<int>(std::round(y)),
            static_cast<int>(std::round(w)),
            static_cast<int>(std::round(h))
        };
    }
};

// 2D Vector for velocity and position calculations
struct Vec2 {
    float x{0.0f};
    float y{0.0f};
};

// Game states
enum class GameState {
    MainMenu,
    StoryIntro,
    Playing,
    Dialogue,
    LevelComplete,
    GameOver,
    GameWon
};

// Tile types present in levels
enum class TileType : char {
    Empty = ' ',
    Brick = '#',
    Gem = 'G',
    Trophy = 'T',
    Door = 'D',
    Fire = 'F',
    Water = 'W',
    Spike = 'S',
    Jetpack = 'J',
    NPC = 'N',
    Enemy = 'E',
    PlayerStart = 'P'
};
