# Neon Block Blast

A modern, highly polished clone of the Block Blast puzzle game, built entirely from scratch in C using the Raylib framework.

## Core Features

- **Classic 8x8 Puzzle Logic**: Place shapes, clear full rows and columns, and build combos.
- **Cyberpunk Neon Aesthetic**: High-contrast pastel color palette with drop-shadows and inner glows.
- **Smooth Physics**: Blocks slide in smoothly and rubber-band back to their origin using Linear Interpolation (Lerp) if placed incorrectly.
- **Ghost Holograms**: Translucent highlights show exactly where pieces will snap before dropping them.
- **Explosive Particles & Screen Shake**: Clearing lines triggers a screen shake and detonates the blocks into gravity-affected glowing particles.
- **Procedural Audio**: Embedded sound effects for satisfying block placements and line clears.
- **Custom UI**: Built with a borderless, undecorated custom title bar and custom window dragging logic.

## Build Instructions

**Requirements:**
- A standard C Compiler (GCC, MSVC, Clang)
- CMake 3.5 or higher

### Steps

1. Clone the repository:
```bash
git clone https://github.com/Luigicoding2/Block-blast.git
cd Block-blast
```

2. Configure and build via CMake (this will automatically fetch Raylib):
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

3. Run the executable located in your build directory.
