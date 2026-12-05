# Typing Game

A 2D typing game written in C++ with [SFML 2](https://www.sfml-dev.org/). Bombs fly
towards a row of planes; type the word on a bomb to destroy it before it hits its
plane. Each lost plane costs a life. The game tracks score, words per minute and
accuracy per user profile.

![A level in progress: five planes on the left, bombs carrying words flying towards them](docs/screenshot.png)

## Requirements

- A C++17 compiler (MSVC 2022, Clang or GCC)
- [CMake](https://cmake.org/download/) 3.21 or newer
- **SFML 2.5 or 2.6** (graphics, window and system modules). SFML 3 is **not**
  compatible: its API changed and this code uses the SFML 2 API.

## Project layout

```
CMakeLists.txt     Build for every platform
src/
  main.cpp         Start-up and the screen loop
  app.h            Session state shared by the screens
  menus.cpp        Loading, title, help, profile, scoreboard and game over screens
  game.cpp         The game itself
  profiles.*       Reading and saving player profiles
  bomb.*, plane.*  Game objects
  button.*, input.*, text.*, frame.*, fade.*   UI widgets
assets/            Images, font and word lists
```

The game looks for `assets/` in the folder it is started from, and falls back to
the `assets/` folder of the source tree it was built from, so it runs from any
folder on the machine that built it.

## Building and running

Every platform uses the same two CMake commands; only installing SFML differs.

### Windows

1. Install Visual Studio 2022 with the **Desktop development with C++**
   workload (it includes CMake).
2. Download SFML 2.6 for Visual C++ 17 (2022), 64-bit, from
   <https://www.sfml-dev.org/download/sfml/2.6.2/> and extract it to `C:\SFML`.
3. In a **Developer PowerShell for VS 2022**, from the project folder:

```bash
cmake -S . -B build -DSFML_DIR=C:/SFML/lib/cmake/SFML
```

```bash
cmake --build build --config Release
```

```bash
build\Release\typing-game.exe
```

The build copies the SFML DLLs next to the executable. To work in the IDE
instead, open the project folder in Visual Studio (File > Open > Folder); it
reads `CMakeLists.txt` directly. Set `SFML_DIR` in CMake settings.

### macOS

```bash
brew install cmake sfml@2
```

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix sfml@2)"
```

```bash
cmake --build build
```

```bash
./build/typing-game
```

Use `sfml@2`, not `sfml`: the plain formula is SFML 3.

### Linux

Install a compiler, CMake and the SFML 2 development package:

| Distribution | Command |
| --- | --- |
| Ubuntu 22.04 / 24.04, Debian 12 | `sudo apt install build-essential cmake libsfml-dev` |
| Fedora | `sudo dnf install gcc-c++ cmake SFML-devel` |
| Arch / Manjaro | `sudo pacman -S base-devel cmake` (the `sfml` package is SFML 3, so build 2.6 from source as below) |

If your distribution only ships SFML 3, build 2.6 from source:

```bash
git clone -b 2.6.x https://github.com/SFML/SFML && cmake -S SFML -B SFML/build && cmake --build SFML/build && sudo cmake --install SFML/build
```

Then, from the project folder:

```bash
cmake -S . -B build
```

```bash
cmake --build build
```

```bash
./build/typing-game
```

## How to play

1. **Play!** opens profile creation the first time; create a username and password.
2. Pick a difficulty (Easy to Insane uses 3- to 6-letter words) and press **Play!**.
3. Type the word on a bomb to lock onto it, then finish the word to destroy it.
   Every bomb on screen starts with a different letter.
4. Fill the progress bar to clear the level. Losing three planes ends the game.

Every key you press during a level counts: a correct letter scores 5 points, a
wrong one costs 1 point and lowers your accuracy. WPM counts correct letters only,
five letters to a word.

Profiles, best scores and best WPM are saved to `assets/users.txt` as
`username,password,wpm,highScore,active`. The file is not tracked by git.
Passwords are stored in plain text, so don't reuse a real one.
