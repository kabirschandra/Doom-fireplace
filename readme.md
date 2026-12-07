# Doom Fireplace

A simple real-time fire simulation written in C using SDL3, inspired by the classic Doom fire effect.

The simulation uses a two-dimensional heat buffer, stochastic heat propagation and a 37-colour palette to generate animated, pixelated flames. SDL3 is used to render the framebuffer and manage the application window.

## Features

- Real-time procedural fire generation.
- Randomised horizontal and vertical heat propagation.
- Configurable heat dissipation.
- 37-colour fire palette ranging from black to white.
- Separate simulation and rendering buffers.
- Nearest-neighbour texture scaling for a retro pixelated appearance.
- Configurable simulation resolution and window scaling.
- Approximately 60 FPS frame rate limiting.

## Dependencies

- C compiler (Clang or GCC)
- SDL3
- pkg-config

## Compilation

Ensure SDL3 is installed and accessible through `pkg-config`.

```bash
mkdir -p bin

clang ./src/main.c $(pkg-config --cflags --libs sdl3) -o ./bin/main_bin
```

For debugging with AddressSanitizer:

```bash
clang -g -O0 -fsanitize=address ./src/main.c \
    $(pkg-config --cflags --libs sdl3) \
    -o ./bin/main_bin
```

## Running

```bash
./bin/main_bin
```

Close the application window to terminate the simulation.

## How It Works

The simulation maintains two buffers:

- `fireBuffer` — stores the heat intensity of each pixel as an 8-bit unsigned integer.
- `frameBuffer` — stores the corresponding 32-bit RGB colour of each pixel.

The bottom row of the fire buffer acts as a continuous heat source and is replenished every frame.

Heat propagates upwards with random horizontal and vertical displacement. During propagation, a random amount of heat is lost, producing variations in flame height, shape and intensity.

Each heat intensity is mapped to a corresponding colour using the fire palette:

```c
frameBuffer[i] = firePalette[fireBuffer[i]];
```

The framebuffer is then transferred to an SDL3 streaming texture, scaled and presented to the window.

## Configuration

Simulation parameters can be modified directly in `src/main.c`.

| Parameter | Default | Description |
|---|---:|---|
| `WIDTH` | 100 | Simulation width in pixels |
| `HEIGHT` | 50 | Simulation height in pixels |
| `SCALE` | 4 | Window scaling factor |
| `verticalDiffusion` | 2 | Maximum upward displacement |
| `horizontalDiffusion` | 2 | Maximum horizontal displacement |
| `heatLoss` | 2 | Maximum heat lost during propagation |
| `targetFrameRate` | 1/60 | Target frame duration in seconds |

The default simulation resolution is 100 × 50 pixels, displayed in a 400 × 200 window.

## Project Structure

```text
Doom-fireplace/
├── src/
│   └── main.c
├── bin/
│   └── main_bin
└── README.md
```

## Technical Concepts

This project explores:

- Procedural graphics generation
- Framebuffer manipulation
- Packed RGB pixel formats
- Stochastic simulations
- Colour lookup tables
- Texture rendering
- Real-time application loops
- Memory management and pointer arithmetic

## Potential Improvements

- Configurable wind direction and strength.
- Alternative fire colour palettes.
- Interactive simulation controls.
- Adjustable heat source intensity.
- Fullscreen rendering.
- Double-buffered heat propagation.
- Dynamic window resizing.

