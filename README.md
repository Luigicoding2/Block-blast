# Neon Block Blast

A highly polished, "juiced-up" clone of the classic Block Blast puzzle game, built entirely from scratch in **C** using the **Raylib** framework.

## Features
- 🧩 **Classic 8x8 Puzzle Logic**: Place shapes, clear full rows and columns, and rack up combos.
- 🎨 **Cyberpunk Neon Aesthetic**: High-contrast pastel color palette with sleek drop-shadows and inner glows.
- 💨 **Smooth Physics**: Blocks slide in smoothly and rubber-band back to their origin using Linear Interpolation (Lerp) if placed incorrectly.
- 👻 **Ghost Holograms**: Translucent highlights show exactly where pieces will snap before you drop them.
- 💥 **Explosive Particles & Screen Shake**: Clearing lines violently shakes the screen and detonates the blocks into dozens of gravity-affected glowing particles!
- 🎵 **Synthesized Audio**: Procedurally generated sound effects for satisfying block placements and massive line clears.
- 🖥️ **Custom UI**: Built with a sleek, borderless/undecorated custom title bar and window dragging logic.

## How to Build

Requirements:
- C Compiler (GCC, MSVC, Clang)
- CMake 3.5+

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

3. Run the executable in your `build` directory!

---
*Built with pure C and Raylib for maximum performance and fun!*
