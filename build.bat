@echo off
cd /d "%~dp0"
echo Compiling Dangerous Relics (C++17 / SDL2)...

g++ -std=c++17 -O2 -Iinclude -I"third_party/SDL2-2.28.5/i686-w64-mingw32/include" -L"third_party/SDL2-2.28.5/i686-w64-mingw32/lib" src/main.cpp src/Game.cpp src/Player.cpp src/Enemy.cpp src/NPC.cpp src/DialogueSystem.cpp src/Level.cpp src/Camera.cpp src/HUD.cpp src/AssetManager.cpp -lmingw32 -lSDL2main -lSDL2 -o DangerousRelics.exe

if %ERRORLEVEL% EQU 0 (
    echo Build successful: DangerousRelics.exe created!
) else (
    echo Build failed with error code %ERRORLEVEL%
)
pause
