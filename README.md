# Queen Solver - Brute Force

A C++ brute force solver for the LinkedIn Queen Game puzzle, featuring a GUI with image and text I/O.

## Quick Start (No Compilation Needed)

The `bin/` folder contains the pre-built executable and all required DLLs. Just run:

```bash
bin\queen_solver_gui.exe
```

Or double-click `run_gui.bat`.

## Building from Source

Only needed if you want to recompile.

### Dependencies

|    Library    |   Version   |                        Download                         |
|---------------|-------------|---------------------------------------------------------|
| MinGW-W64 GCC | 11+ (C++17) | [winlibs.com](https://winlibs.com/)                     |
| OpenCV        | 4.9.0+      | [opencv.org/releases](https://opencv.org/releases/)     |
| GLFW          | 3.4+        | [glfw.org/download](https://www.glfw.org/download.html) |
| Dear ImGui    | 1.90.1      | Included in `imgui/`                                    |

MinGW GCC must be in your system PATH. OpenCV must be built with MinGW (not MSVC). Use the `lib-mingw-w64` variant for GLFW.

### Setup

```bash
copy config.template.bat config.bat   # 1. Copy config template
notepad config.bat                     # 2. Set your OpenCV & GLFW paths
build_gui.bat                          # 3. Build (also copies DLLs to bin/)
```

Or with Make:
```bash
copy config.template.mk config.mk     # Edit with your paths
make all                               # Build + package DLLs
```

### IDE Setup (Optional)

For clangd autocomplete:
```bash
copy .clangd.template .clangd
copy compile_flags.txt.template compile_flags.txt
```
Then edit both files with your library paths and restart your IDE.

## Usage

The GUI supports:
- Text input   : Board as character grid (each character = one color region)
- Image input  : Colored grid image (set board size n for n x n tiles)
- Text output  : Solution as character grid with `#` for queens
- Image output : Solved board with queen icon overlay

Non-square boards and boards where number of colors != n are detected and reported as unsolvable.

## Algorithm

Brute force: try all possible queen placements (one per color), validate each. Rejects non-square boards and boards where number of colors != n immediately.

- Time  : O(n² x n^n) where n = board side length (= number of colors)
- Space : O(n²)

## Project Structure

```
Tucil1_13524011/
├── src/                        # Source code
│   ├── main_gui.cpp            # Entry point
│   ├── gui.cpp/h               # ImGui interface
│   ├── bf_queen.cpp/h          # Brute force solver
│   ├── bf_queen_gui.cpp/h      # Solver with progress callbacks
│   ├── output.cpp/h            # Image/text I/O (OpenCV)
│   └── input.cpp/h             # Text input parsing
├── imgui/                      # Dear ImGui (included)
├── test/                       # Test cases
├── doc/                        # Report
├── bin/                        # Pre-built exe + DLLs (portable)
├── build_gui.bat               # Build script
├── run_gui.bat                 # Run script
├── config.template.bat         # Config template (batch)
├── config.template.mk          # Config template (make)
├── Makefile                    # Make build system
└── README.md
```

Files in `.gitignore` (user-specific): `config.bat`, `config.mk`, `.clangd`, `compile_flags.txt`

## Troubleshooting

|             Problem            |                                  Fix                                  |
|--------------------------------|-----------------------------------------------------------------------|
| `config.bat not found`         | Only needed for building. To run, just use `bin\queen_solver_gui.exe` |
| `*.dll not found` at runtime   | Make sure the DLLs are in the same folder as the exe (`bin/`)         |
| `Cannot find -lopencv_core490` | Check `%OPENCV_DIR%\x64\mingw\lib` exists with `.dll.a` files         |
| `Cannot find -lglfw3`          | Check `%GLFW_DIR%\lib-mingw-w64\libglfw3.a` exists                    |
| LSP red squiggles              | Update paths in `.clangd`, restart IDE                                |
