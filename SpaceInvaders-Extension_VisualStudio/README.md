# Space Invaders — extension package

The finished Week 13 game. Add **two** of the feature requests R1 … R6 (see the
slides). The pictures are given; the logic is yours.

## Rules

- New classes and functions go in `headers/Extension.hpp` and `Extension.cpp`
  (empty, already in the build).
- You can modify any file. Mark each change with `// R1`, `// R3`, …
- **Do not add new files.** A new `.cpp` is not in `CMakeLists.txt`, so the build breaks.

## Build and run

**Windows, Visual Studio (Developer PowerShell):**
```
cmake -S . -B build-msvc -A x64
cmake --build build-msvc --config Debug --parallel 4
.\build-msvc\Debug\space_invaders.exe
```

**Windows, MSYS2 UCRT64:**
```
cmake -S . -B build-gnu -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=g++
cmake --build build-gnu --parallel 4
./build-gnu/space_invaders.exe
```

**Mac (Terminal):**
```
cmake -S . -B build -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel 4
./build/space_invaders
```

Line 1 only once. After every change: lines 2 and 3.

## Pictures

All in `visual/DrawExtension.hpp`. Call them in `visual/main.cpp`, step 3 (draw):

| Request | What to do |
|---|---|
| R1 Levels | `drawLevel(window, level, levelCount);` |
| R2 Diver | Return `'D'` from `type()`: `drawFleet` draws it. Outside the fleet: `drawDiver(window, rect);` |
| R3 Power-up | `drawPowerUp(window, rect);` and `drawRapidFire(window, timeLeft, 5.0f);` |
| R4 Boss | `drawBoss(window, rect, hp, maxHp, angry);` (HP bar included) |
| R5 Level file | Nothing to draw. Build the path from `GAME_FOLDER`, as `Game.cpp` does for `highscores.txt` |
| R6 Agent | `drawKeys(window, true);` while your agent plays |

## Keys

N and Tab already call `Game::nextLevel()` and `Game::toggleAgent()`. Both are
empty (end of `visual/Game.cpp`): fill them in for R1 and R6.

## Submit

On Cyber Campus: this folder as a zip, without the build folders, and your PPT
slides as a PDF file (which two requests you built, what you added or changed,
and the C++ concepts you used).
