# 1945 — Arcade Shooter (C & Raylib)

A school project paying tribute to classic vertical scrolling arcade shoot 'em ups in the style of 1945, developed entirely in C using the Raylib graphics library. The project combines fast-paced gameplay with a performance-oriented modular architecture, based on object pooling, event-driven (kinda) management, and automated unit testing.

---

## User Guide

### Game Objective
Pilot your fighter trhoug enemy airspace, shoot down waves of opposing aircraft, dodge incoming projectiles, and rack up the highest possible score before running out of lives.

### Controls
| Action | Key |
| :--- | :--- |
| **Move** | `W` `A` `S` `D` |
| **Fire** | `Spacebar` (`SPACE`) |
| **Quit Game** | `ESC` |

### Core Mechanics
* **Health and Lives:** The player starts with **3 lives** and **100 health points**. Taking hits or colliding with an enemy aircraft reduces health; when health drops to zero, you lose a life and receive a brief invulnerability window upon respawning.
* **Collisions and Scoring:** Shooting down an enemy aircraft awards points displayed on the bottom UI panel. A direct collision between the player and an enemy also results in the instant destruction of the opposing aircraft.
* **Visual and Sound Effects:** Every impact and destruction triggers multi-frame sprite animations and dedicated audio feedback, accompanied by a background soundtrack.

---

## Developer Guidelines

### Architecture and Project Structure
The codebase is divided into independent modules with a clean separation between logic, rendering, and resource management:

```text
AIV_1945/
├── include/          # Header files (.h) with public interfaces and data structures
├── src/              # Implementations (.c) of game systems
│   ├── main.c        # Entry point, game loop, and callbacks
│   ├── pool.c        # GenericPool_t for zero-overhead runtime allocation
│   ├── player.c      # Movement, screen bounds, shooting, and lives/health management
│   ├── enemy.c       # Enemy spawning, AI, and lifecycle
│   ├── bullet.c      # Player and enemy projectile management
│   ├── collision.c   # AABB collision detection and VFX/SFX event triggers
│   ├── vfx.c         # Explosion and impact animations via texture atlas
│   ├── renderer.c    # Scaled rendering, level scrolling, and sprite atlas
│   ├── ui.c          # Bottom HUD (lives, health bar, score)
│   └── sfx.c         # Streaming music and sound effects management
├── tests/            # Unit test suite with Clove-Unit
├── resources/        # Texture atlases, UI graphics, and audio files
├── lib/              # Raylib libraries and DLLs
└── CMakeLists.txt    # Build configuration for the game and tests
```

## Conventions and Design Choices

	- Object Pooling (GenericPool_t): Dynamic entities such as bullets, enemies, and visual effects are pre-allocated at startup to avoid memory allocations/deallocations during the game loop.

    - Decoupling via Callbacks: The collision module does not depend directly on vfx or sfx; instead, it notifies events via function pointers (onVFX), keeping modules isolated and easy to test.

    - Naming Convention: Public functions follow the module prefix in PascalCase (Module_Action, e.g. Pool_Init, Player_Update, VfxPool_Spawn).

    - Unit Testing: Some module or bugfix include dedicated tests in tests/test_main.c verifying both edge cases (NULL parameters, 0 capacity) and nominal behavior.

## Build and Run (CMake)
Prerequisites

    - C Compiler (MSVC / Visual Studio Build Tools on Windows, GCC, or Clang)

    - CMake (version 3.18 or higher)

    - Raylib Library placed inside the include/ and lib/ directories (already in the include folder)

## Building the Game

From the project root directory:

#### 1. Generate build files
`cmake -B .\build`

#### 2. Build the main executable
`cmake --build .\build\ --target 1945`

#### 3. Launch the game
`.\build\Debug\1945.exe`

## Building and Running Unit Tests

The CMakeLists.txt includes a separate target (1945_tests) that compiles all engine modules excluding src/main.c:
PowerShell

#### 1. Generate build files
`cmake -B .\build`

#### 2. Build the test suite
`cmake --build .\build\ --target 1945_tests`

#### 3. Run the tests from the terminal
`.\build\Debug\1945_tests.exe`

## Showcase

You can find a brief video of the game and the tests [here](https://youtu.be/6zofOMdseM8)

## Special Thanks

Clove-Unit: A special thanks to fdefelici for creating [Clove-Unit](https://github.com/fdefelici/clove-unit), the single-header C library used to write and run the project's entire unit test suite. 

Raylib: Thanks to Ramon Santamaria and the Raylib community for the simple and powerful framework this game runs on.