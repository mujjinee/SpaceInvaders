# Space Invaders — extension package

This folder uses the Visual Studio project's R4 Boss and R6 Agent implementations.
The game starts in R4 with keyboard controls. Press **Tab** to turn R6
automatic control on or off during the same run.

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

## Keys

- **Left/Right** or **A/D** moves the ship, and **Space** fires.
- **N** moves to the next level.
- **Tab** switches between keyboard and agent control.
- **R** restarts, **H** applies test damage, and **Esc** quits.

## Feature documentation

- R4 boss — [Design](R4sw설계서.md) · [Code analysis](R4구현코드.md)
- R6 agent — [Design](R6sw설계서.md) · [Code analysis](R6구현코드.md)

