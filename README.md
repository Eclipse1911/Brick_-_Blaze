# Dangerous Relics: The Lost Catacombs

A complete 2D side-scrolling tile-based platformer built in **C++17** and **SDL2**, inspired by John Romero's legendary MS-DOS classic *"Dangerous Dave"* (1990).

Featuring original characters, storyline, quest mechanics, NPC dialogue, 5 progressively challenging levels, variable jump physics, jetpack mechanics, and procedural pixel art that runs out-of-the-box with **zero external asset dependencies**.

**Contents:** [Project structure](#1-project-folder-structure) · [Gameplay & controls](#2-core-gameplay--controls) · [Level map](#3-plain-text-level-map-legend) · [Build instructions](#4-build-instructions) · [Graphics & font fallback](#5-built-in-procedural-graphics--font-fallback) · [Ideas](#6-ideas-for-extending-the-game)

---

## 1. Project Folder Structure

```
game/
├── CMakeLists.txt              # Cross-platform CMake build configuration
├── Makefile                    # Universal Makefile (Linux, macOS, MSYS2)
├── README.md                   # Complete documentation and build guide
├── assets/                     # Optional folder for custom PNG sprites and TTF fonts
├── levels/                     # Plain-text ASCII level maps
│   ├── level1.txt              # Chamber 1: The Vault Entrance (Basics, Fire)
│   ├── level2.txt              # Chamber 2: Subterranean Caverns (Water, Spikes, Enemy, Quest)
│   ├── level3.txt              # Chamber 3: The Jetpack Heights (Jetpack, Vertical Climb)
│   ├── level4.txt              # Chamber 4: Hazardous Foundry (Dual Patrols, Molten Traps)
│   └── level5.txt              # Chamber 5: The Master Sanctum (Final Gauntlet)
├── include/                    # C++ Header files
│   ├── Common.h                # Global constants, physics tuning, math types, state enums
│   ├── AssetManager.h          # Texture cache, TTF font & procedural 8x8 font fallback
│   ├── Camera.h                # Clamped 2D scrolling viewport
│   ├── DialogueSystem.h        # Typewriter dialogue box, speaker badges, quest states
│   ├── Entity.h                # Base class for player, enemies, and NPCs
│   ├── Player.h                # Variable jump physics, jetpack fuel, AABB collisions
│   ├── Enemy.h                 # Patrolling mechanoid drone with ledge/wall detection
│   ├── NPC.h                   # Interactive story characters with proximity detection
│   ├── Level.h                 # Plain-text tile map parser and tile rendering
│   ├── HUD.h                   # Top retro dashboard (Score, Level, Lives, Fuel, Alerts)
│   └── Game.h                  # Fixed-timestep 60 FPS engine orchestrator
└── src/                        # C++ Implementation files
    ├── main.cpp
    ├── Game.cpp
    ├── Player.cpp
    ├── Enemy.cpp
    ├── NPC.cpp
    ├── DialogueSystem.cpp
    ├── Level.cpp
    ├── Camera.cpp
    ├── HUD.cpp
    └── AssetManager.cpp
```

---

## 2. Core Gameplay & Controls

| Action | Keyboard Input |
|---|---|
| **Move Left / Right** | `A` / `D` or `Left Arrow` / `Right Arrow` |
| **Jump** (Variable Height) | `Space` or `W` or `Up Arrow` (Release early for a short hop!) |
| **Jetpack Thrust** | Hold `Space`, `W`, or `Up Arrow` while in the air (requires fuel) |
| **Talk to NPC** | `E` (When standing near an NPC) |
| **Advance Dialogue** | `E`, `Space`, or `Enter` |
| **Start / Continue** | `Enter` or `Space` |
| **Return to Menu / Quit** | `Esc` or `Q` |

### Key Mechanics:
- **Trophy & Exit Door**: Each chamber has a sealed exit door (`D`). You must locate and grab the **Golden Trophy** (`T`) to unlock the door. Once unlocked, the HUD flashes `"GO THRU THE DOOR!"`!
- **Variable Jump**: Light taps create low hops to avoid ceiling hazards; holding the jump key delivers maximum clearance.
- **Jetpack System**: Collect fuel canisters (`J`) or complete NPC quests to refuel. Thrust upward against gravity while fuel lasts.
- **Axis-Separated AABB Collisions**: Resolves horizontal movement then vertical movement against solid bricks to prevent tunneling or corner catching.
- **Hazards**: Touching Fire (`F`), Acid Water (`W`), Spikes (`S`), or Patrolling Drones (`E`) costs 1 life and resets you to the chamber spawn point.
- **NPC Quests**:
  - **Chamber 1 (Barnaby)**: Teaches movement controls and hazard warnings.
  - **Chamber 2 (Jennifer)**: Requests 5 blue gems. Completing her quest awards an **Extra Life**!
  - **Chamber 3 (Silas)**: Rewards you with **100% Jetpack Fuel** to cross massive spike pits.

---

## 3. Plain-Text Level Map Legend

Each level is stored as a standard text file in `levels/levelX.txt` (32x32 pixels per tile):

| Character | Tile Object | Description |
|:---:|---|---|
| `#` | **Brick Wall** | Solid obstacle with stone highlights and mortar |
| `P` | **Player Spawn** | Starting position of the explorer |
| `G` | **Gem** | Collectible (+100 score, used for NPC quests) |
| `T` | **Golden Trophy** | Required key item to unlock the exit door |
| `D` | **Exit Door** | Sealed until Trophy is acquired |
| `F` | **Fire Hazard** | Burning flame pit (Instant death) |
| `W` | **Water Pool** | Deep bubbling acid lake (Instant death) |
| `S` | **Spikes** | Sharp floor spikes (Instant death) |
| `J` | **Jetpack Canister** | Refills 100% jetpack fuel |
| `E` | **Enemy Drone** | Patrolling guardian with red glowing eye |
| `N` | **NPC** | Story character you can speak with (`E`) |
| ` ` | **Empty Space** | Air / traversable space |

---

## 4. Build Instructions

### Option A: Windows via MSYS2 (Recommended for MinGW)
1. Install MSYS2 from [msys2.org](https://www.msys2.org/).
2. Open the **MSYS2 UCRT64** terminal and install packages:
   ```bash
   pacman -Syu
   pacman -S mingw-w64-ucrt-x86_64-gcc \
             mingw-w64-ucrt-x86_64-cmake \
             mingw-w64-ucrt-x86_64-ninja \
             mingw-w64-ucrt-x86_64-SDL2 \
             mingw-w64-ucrt-x86_64-SDL2_image \
             mingw-w64-ucrt-x86_64-SDL2_ttf
   ```
3. Navigate to the project directory and build with CMake:
   ```bash
   mkdir build && cd build
   cmake -G Ninja ..
   ninja
   ./DangerousRelics.exe
   ```

### Option B: Windows via vcpkg (Visual Studio)
1. Install dependencies via vcpkg:
   ```cmd
   vcpkg install sdl2 sdl2-image sdl2-ttf:x64-windows
   ```
2. Build with CMake:
   ```cmd
   mkdir build
   cd build
   cmake .. -DCMAKE_TOOLCHAIN_FILE=[path-to-vcpkg]/scripts/buildsystems/vcpkg.cmake
   cmake --build . --config Release
   Release\DangerousRelics.exe
   ```

### Option C: Linux (Ubuntu / Debian / Raspberry Pi OS)
1. Install dependencies:
   ```bash
   sudo apt update
   sudo apt install -y build-essential cmake libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev
   ```
2. Build using CMake:
   ```bash
   mkdir build && cd build
   cmake ..
   make -j$(nproc)
   ./DangerousRelics
   ```
   *(Or simply run `make` directly using the included universal Makefile!)*

### Option D: macOS (via Homebrew)
1. Install dependencies:
   ```bash
   brew install cmake sdl2 sdl2_image sdl2_ttf
   ```
2. Build using CMake or Make:
   ```bash
   mkdir build && cd build
   cmake ..
   make -j
   ./DangerousRelics
   ```

---

## 5. Built-in Procedural Graphics & Font Fallback

The game contains an internal procedural asset generator and an 8x8 bitmap font engine directly inside `AssetManager.cpp`:
- If no external image files are provided, the engine automatically synthesizes clean pixel-art textures (explorer sprite sheet, shiny gems, golden chalices, fire animation, mechanical drones, dialog boxes, and brickwork).
- It never crashes due to missing assets!
- To replace any procedural graphic with a custom PNG sprite:
  Drop your custom PNGs into the `assets/` directory and load them via `AssetManager::loadTexture("tile_brick", "assets/brick.png")`.

---

## 6. Ideas for Extending the Game

1. **Boss Fights**: Add a multi-tile Boss guardian in Chamber 5 with jumping patterns and projectile attacks that must be defeated to reveal the final Trophy.
2. **Audio & Sound Effects**: Integrate `SDL2_mixer` for authentic retro jump beeps, gem collection chimes, jetpack engine hiss, and classic chiptune music.
3. **Particle System**: Emit smoke puffs and sparks when using the jetpack or collecting gems.
4. **Secret Rooms & Warp Zones**: Hidden breakable brick walls leading to bonus treasure vaults.
5. **High Score & Save System**: Save high scores, unlocked levels, and speedrun records to a local JSON or text file.
