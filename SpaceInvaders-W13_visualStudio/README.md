# Space Invaders — Week 13 package (PA3 + PA4)

You write the **game logic** (`PA3.cpp`, `PA4.cpp`). The window, drawing and
keyboard code are provided in `visual/`. You never need to write SFML code.

```
SpaceInvaders-W13/
    PA1.cpp        released solution (you may paste your own PA1.cpp instead)
    PA2.cpp        released solution (you may paste your own PA2.cpp instead)
    PA3.cpp        <- paste your Elice PA3.cpp here
    PA4.cpp        <- paste your Elice PA4.cpp here
    headers/       the same read-only headers as on Elice
    visual/        provided: window, drawing, keyboard (read it if you are curious)
    CMakeLists.txt build instructions
    README.md      this file
```

This is a **new folder**. Keep your Week 12 folder as it is.

## 1. Unzip and open the terminal

Exactly as in Week 12: unzip to a simple path such as `C:\cpp\SpaceInvaders-W13` or
`Documents/SpaceInvaders-W13`, open the terminal from the setup tutorial, and `cd`
into the folder that contains `CMakeLists.txt`.

## 2. Build and run

**Windows, Visual Studio 2019, 2022 or 2026 (Developer PowerShell):**
```
cmake -S . -B build-msvc -A x64
cmake --build build-msvc --config Debug --parallel 4
.\build-msvc\Debug\space_invaders.exe
```
The first line finds your Visual Studio by itself. `cmake --version` must show 3.28
or newer (4.2 or newer for VS 2026).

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

The first build downloads SFML again (a few minutes). Later builds are fast.

## 3. Put your code in

Paste your whole Elice `PA3.cpp` / `PA4.cpp` over the file here, save, then run only
the **build** and **run** commands again. You can test PA3 and PA4 one at a time:

| `PA3.cpp` | `PA4.cpp` | What you should see |
|---|---|---|
| starter | starter | ship and fleet work (PA1, PA2); shots fly through enemies; the game never ends |
| **done** | starter | enemies explode and the score goes up; enemy shots cost lives; shots that meet cancel; the game never ends and R does nothing |
| starter | **done** | press H three times: GAME OVER; R starts a new round |
| **done** | **done** | the full game: win, lose, restart, and a top-5 table saved in `highscores.txt` |

The bottom-right corner shows `PA1 OK PA2 OK PA3 -- PA4 --` and turns into `OK` as
the game sees each part working.

## 4. Controls

| Key | Action |
|---|---|
| Left / Right (or A / D) | move |
| Space | shoot |
| R | new round (after a win or a loss) |
| H | lose a life (to test game over quickly) |
| Esc | quit |
| letters, Backspace, Enter | type your name after a top-5 score |

The high-score file `highscores.txt` is created in **this folder**, next to
`CMakeLists.txt`, after your first top-5 score. Delete it to start a fresh table.

## 5. If something goes wrong

| Problem | First thing to try |
|---|---|
| `cmake` or `cl` "not found" | You are in the wrong terminal. Use the one from the setup tutorial. |
| Your change does not show up | Save, close the old game window, run the **build** command again, then run. |
| Compile error in `PA3.cpp` / `PA4.cpp` | Your file must compile on Elice first. Copy the **whole** file. |
| The table is always empty | Check your `HighScores::load` (PA4 group 4 on Elice). |
