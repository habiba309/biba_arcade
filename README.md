# Game Arena

Game Arena is a C++17 console application and reusable board-game framework built for the CS213 Object-Oriented Programming course at the Faculty of Computers and Artificial Intelligence, Cairo University.

The project bundles a shared game framework, multiple board-game implementations, a menu-driven launcher, standalone demo executables, and a small AI evaluation target.

## Included Games

The main launcher currently exposes 13 games:

1. Tic-Tac-Toe Infinity
2. Tic-Tac-Toe Word
3. Tic-Tac-Toe Misere
4. SUS
5. Numerical Tic-Tac-Toe
6. Pyramid Tic-Tac-Toe
7. Tic-Tac-Toe 5x5
8. Connect 4
9. Tic-Tac-Toe Diamond
10. Tic-Tac-Toe Memory
11. Tic-Tac-Toe Obstacles
12. Tic-Tac-Toe 4x4
13. Tic-Tac-Toe Ultimate

## Project Layout

```text
.
|-- CMakeLists.txt          # Top-level build configuration
|-- include/                # Public headers
|   |-- core/               # Shared framework classes
|   |-- games/              # Game-specific board and UI headers
|   `-- ai/                 # AI strategy interfaces and implementations
|-- src/                    # Main application and framework source files
|   |-- games/              # Game implementations
|   `-- ai/                 # AI implementations
|-- demo/                   # Standalone demo entry points for each game
|-- test/                   # AI/statistics playground target
`-- res/                    # Runtime resources such as the word dictionary
```

## Requirements

- A C++17-compatible compiler
- CMake 3.10 or newer

## Build

### Windows

If you are using Visual Studio with CMake support, open the project folder and build the `GameArena` target.

From PowerShell, you can also build it manually:

```powershell
cmake -S . -B build
cmake --build build --config Debug
```

The main executable will be generated in the build output directory.

### Linux or macOS

```bash
cmake -S . -B build
cmake --build build
```

## Run

Run the main launcher after building:

### Windows

```powershell
.\build\Debug\GameArena.exe
```

If you are using a multi-config generator such as Visual Studio, your executable may also appear under a configuration-specific folder such as `build\Debug\` or `out\build\x64-Debug\`.

### Linux or macOS

```bash
./build/GameArena
```

When the program starts, `GameHub` shows a numbered menu and launches the selected game.

## Demo Targets

The `demo/` directory builds one executable per game. This is helpful if you want to work on or test a single game in isolation.

Examples:

- `ttt_infinity_demo`
- `ttt_word_demo`
- `ttt_misere_demo`
- `sus_demo`
- `ttt_num_demo`
- `ttt_pyramid_demo`
- `ttt_diamond_demo`
- `ttt_5x5_demo`
- `connect4_demo`
- `ttt_4x4_demo`
- `ttt_memory_demo`
- `ttt_obstacles_demo`
- `ttt_ultimate_demo`

## AI Support

The project includes reusable AI strategy components under `include/ai/` and `src/ai/`, including:

- Random-move strategies
- Minimax-based strategies
- Game-specific AI variants for selected boards

There is also a separate executable in `test/` named `colosseumOfFools` that can run repeated matches and print aggregate win/draw statistics.

## Notes

- The build copies `res/` into the output directory so runtime assets stay available.
- `res/dic.txt` is used by Word Tic-Tac-Toe.
- Testing is present as a standalone executable target, but CTest is not enabled in the top-level CMake configuration yet.

## Team

- Ahmad Amin
- Ahmed Osama
- Habiba Atef

## License

This project is distributed under the terms of the [LICENSE](LICENSE) file.
