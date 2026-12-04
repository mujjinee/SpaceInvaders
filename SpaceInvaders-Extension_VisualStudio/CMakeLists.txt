# CMakeLists.txt -- build instructions for the Space Invaders project.
# This is the same file as in the environment check, with more source files.
cmake_minimum_required(VERSION 3.28)
project(SpaceInvaders LANGUAGES CXX)

# Use the same C++ standard as the course.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# This game only needs graphics and a window.
set(SFML_BUILD_AUDIO OFF CACHE BOOL "Build SFML audio" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "Build SFML networking" FORCE)

# Download and build the course's SFML version (first build only).
include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.0.2
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(SFML)

# Every file of the game. Extension.cpp is yours and is already listed.
# Do not add files: write your code in Extension.cpp / headers/Extension.hpp.
add_executable(space_invaders
    PA1.cpp
    PA2.cpp
    PA3.cpp
    PA4.cpp
    Extension.cpp
    visual/Draw.cpp
    visual/DrawExtension.cpp
    visual/DrawWeek13.cpp
    visual/Game.cpp
    visual/Input.cpp
    visual/PixelFont.cpp
    visual/main.cpp
)
target_include_directories(space_invaders PRIVATE headers visual)
target_link_libraries(space_invaders PRIVATE SFML::Graphics)

# The game keeps highscores.txt in THIS folder (next to this file), however
# the game is started: from the terminal or by double-clicking it.
target_compile_definitions(space_invaders PRIVATE GAME_FOLDER="${CMAKE_SOURCE_DIR}")
