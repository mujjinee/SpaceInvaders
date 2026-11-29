# Space Invaders — Week 12 package (PA1 + PA2)

You write the **game logic** (`PA1.cpp`, `PA2.cpp`). The window, drawing and
keyboard code are provided in `visual/`. You never need to write SFML code.

```
SpaceInvaders-W12/
    PA1.cpp        <- paste your Elice PA1.cpp here
    PA2.cpp        <- paste your Elice PA2.cpp here
    headers/       the same read-only headers as on Elice
    visual/        provided: window, drawing, keyboard (read it if you are curious)
    CMakeLists.txt build instructions
    README.md      this file
```

## 1. Unzip

Unzip to a short, simple path, for example `C:\cpp\SpaceInvaders-W12` (Windows) or
`Documents/SpaceInvaders-W12` (Mac).
Avoid OneDrive or iCloud folders, and folder names with spaces or Korean characters.

## 2. Open the terminal from the setup tutorial

| Your route | Terminal |
|---|---|
| Windows, Visual Studio (MSVC) | **Developer PowerShell for VS 2022** |
| Windows, MSYS2 (GNU) | **MSYS2 UCRT64** |
| Mac | **Terminal** |

Go into the folder that contains `CMakeLists.txt`:

```
cd "C:\cpp\SpaceInvaders-W12"                # Windows PowerShell
cd /c/cpp/SpaceInvaders-W12                  # MSYS2 UCRT64
cd "$HOME/Documents/SpaceInvaders-W12"       # Mac
```

## 3. Build and run

These are the commands from the setup tutorial. The **first** build takes
a few minutes because it downloads and builds SFML. Later builds are fast.

**Windows, Visual Studio (Developer PowerShell):**
```
cmake -S . -B build-msvc -G "Visual Studio 17 2022" -A x64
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

The game runs even before you paste anything: you should see the window, the
title and an empty field. The bottom-right corner shows `PA1 -- PA2 --`.

## 4. Put your code in

1. Finish PA1 (or PA2) on Elice until every test group says PASS.
2. Copy **all** of your Elice `PA1.cpp` and paste it over this folder's `PA1.cpp`. Save.
3. Run only the **build** and **run** commands again (not the first `cmake -S` line).

You can test PA1 and PA2 one at a time, in any order:

| `PA1.cpp` | `PA2.cpp` | What you should see |
|---|---|---|
| starter | starter | the window and an empty field — your setup works |
| **done** | starter | the ship moves and shoots; no enemies yet |
| starter | **done** | the fleet appears (red, gold armored, purple rows), marches, turns at the walls and steps down; the ship does not move |
| **done** | **done** | both — shots still fly through the enemies until PA3 (Week 13) |

The bottom-right corner turns into `PA1 OK` / `PA2 OK` when the game sees your
code working.

## 5. Controls

| Key | Action |
|---|---|
| Left / Right (or A / D) | move |
| Space | shoot |
| R | restart |
| H | lose a life (to test `takeDamage`) |
| Esc | quit |

## 6. Editing in an IDE (optional)

You can open the folder in **Visual Studio** (File → Open → Folder) or **VS Code** to
edit files. Building with the terminal commands above always works the same way.

## 7. If something goes wrong

| Problem | First thing to try |
|---|---|
| `cmake` or `cl` "not found" | You are in the wrong terminal. Use the one from step 2. |
| CMake is older than 3.28 | Install a newer CMake (see the setup tutorial), reopen the terminal. |
| "does not appear to contain CMakeLists.txt" | `cd` into the folder that contains `CMakeLists.txt`. |
| Your change does not show up | Save the file, close the old game window, run the **build** command again, then run. |
| Compile error in `PA1.cpp` | Your file must compile on Elice first. Copy the **whole** file. |

More help: the troubleshooting section of the setup tutorial. When you ask for help,
send your OS, the command you ran and the **first** error message.
