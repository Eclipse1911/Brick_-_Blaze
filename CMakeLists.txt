cmake_minimum_required(VERSION 3.16)
project(DangerousRelics VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Source files
set(SOURCES
    src/main.cpp
    src/Game.cpp
    src/Player.cpp
    src/Enemy.cpp
    src/NPC.cpp
    src/DialogueSystem.cpp
    src/Level.cpp
    src/Camera.cpp
    src/HUD.cpp
    src/AssetManager.cpp
)

# Find SDL2 packages (compatible with vcpkg, MSYS2, Homebrew, and Linux)
find_package(SDL2 REQUIRED)
find_package(SDL2_image QUIET)
find_package(SDL2_ttf QUIET)

add_executable(DangerousRelics ${SOURCES})

target_include_directories(DangerousRelics PRIVATE
    include
    ${SDL2_INCLUDE_DIRS}
    ${SDL2_IMAGE_INCLUDE_DIRS}
    ${SDL2_TTF_INCLUDE_DIRS}
)

# Support modern CMake targets or fallback to library variables
if(TARGET SDL2::SDL2)
    target_link_libraries(DangerousRelics PRIVATE SDL2::SDL2)
elseif(TARGET SDL2::SDL2-static)
    target_link_libraries(DangerousRelics PRIVATE SDL2::SDL2-static)
else()
    target_link_libraries(DangerousRelics PRIVATE ${SDL2_LIBRARIES})
endif()

if(TARGET SDL2_image::SDL2_image)
    target_link_libraries(DangerousRelics PRIVATE SDL2_image::SDL2_image)
elseif(SDL2_IMAGE_LIBRARIES)
    target_link_libraries(DangerousRelics PRIVATE ${SDL2_IMAGE_LIBRARIES})
else()
    target_link_libraries(DangerousRelics PRIVATE SDL2_image)
endif()

if(TARGET SDL2_ttf::SDL2_ttf)
    target_link_libraries(DangerousRelics PRIVATE SDL2_ttf::SDL2_ttf)
elseif(SDL2_TTF_LIBRARIES)
    target_link_libraries(DangerousRelics PRIVATE ${SDL2_TTF_LIBRARIES})
else()
    target_link_libraries(DangerousRelics PRIVATE SDL2_ttf)
endif()

if(TARGET SDL2::SDL2main)
    target_link_libraries(DangerousRelics PRIVATE SDL2::SDL2main)
endif()

# Copy levels directory to output directory next to binary
add_custom_command(TARGET DangerousRelics POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/levels
        $<TARGET_FILE_DIR:DangerousRelics>/levels
)
