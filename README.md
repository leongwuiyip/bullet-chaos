# Bullet Chaos

Bullet Chaos is a 2D boss-rush game written in C++ with [SplashKit](https://splashkit.io/). Move through the lobby, choose one of three classes, enter a boss gate, and survive increasingly dense attack patterns. Defeat the first three bosses to unlock the final encounter.

## Features

- Three playable classes with different stats, projectiles, and skills
- Four multi-phase boss encounters
- Homing shots, mines, radial barrages, minions, shields, and telegraphed attacks
- Lobby, combat, pause, class-selection, victory, and game-over states
- Music and sound effects loaded through SplashKit
- Text-file save and load support
- Optional collision and combat debug overlay

## Controls

| Input | Action |
| --- | --- |
| `W` `A` `S` `D` | Move |
| Mouse | Aim |
| Left mouse button | Attack |
| `E` | Start the game, use the current class skill, or advance nearby NPC dialogue |
| `L` | Open/close class selection; on the pause screen, load the saved game |
| `1` | Select Knight on the class-selection screen |
| `2` | Select Archer on the class-selection screen |
| `3` | Select Mage on the class-selection screen |
| `Esc` | Pause/resume |
| `K` | Save while paused |
| `R` | Return to the lobby while paused, or restart after victory/defeat |
| `X` | Toggle the debug overlay |

## Classes

| Class | Play style | Skill |
| --- | --- | --- |
| Knight | Slow and durable, with a large close-range spread attack | Temporarily increases attack size |
| Archer | Fast, with rapid straight shots | Places a stationary high-damage mine |
| Mage | Slower attacks that steer toward the nearest boss or minion | Fires eight homing projectiles in a wide arc |

## How it works

The program opens a `1600 × 900` SplashKit window, loads its audio and data files, creates the initial game state, and then runs a 60 FPS loop:

1. `process_events()` collects keyboard and mouse input.
2. `update_game()` advances the active state and its gameplay systems.
3. `draw_game()` renders the state and calls `refresh_screen(60)`.

The main state machine moves between:

```text
START -> LOBBY -> COMBAT -> VICTORY
                    |
                    +------> GAME_OVER

LOBBY/COMBAT <-> PAUSE
LOBBY/COMBAT <-> CLASS_SWITCHING
```

During combat, player and enemy updates create and move circular projectiles. Collision checks apply damage and remove bullets, while per-boss timers and health thresholds select attacks, stun windows, minion behaviour, and phase changes. The final boss combines mechanics used by the earlier bosses.

Game data is split by responsibility:

| Path | Responsibility |
| --- | --- |
| `main.cpp` | Window creation and top-level game loop |
| `core/` | Game states, resource loading, save/load, constants, and portal data |
| `entities/player/` | Movement, classes, attacks, and skills |
| `entities/enemies/` | Bosses, minions, phases, and attack patterns |
| `entities/npc/` | NPC data and dialogue |
| `mechanics/` | Bullets, movement calculations, and collision handling |
| `ui/` | HUD and screen rendering |
| `utils/` | Reusable dynamic-array implementation |

The save system writes the current map, player position and stats, chosen class, defeated bosses, and class-switch setting to `saved_game.txt`.

## Requirements

- A desktop environment capable of opening a graphical window
- Git
- A C++ compiler supported by SplashKit
- [SplashKit SDK](https://splashkit.io/installation/)

> [!NOTE]
> The committed `mygame` executable is a macOS Apple Silicon binary. Build the game from source for other operating systems or architectures.

## Install

### 1. Install SplashKit

Follow the official guide for your platform:

- [macOS](https://splashkit.io/installation/macos/)
- [Linux](https://splashkit.io/installation/linux/)
- [Windows with MSYS2](https://splashkit.io/installation/windows-msys2/)
- [Windows with WSL](https://splashkit.io/installation/windows-wsl/)

On macOS, Linux, or WSL, SplashKit Manager can be installed with:

```sh
bash <(curl -s https://raw.githubusercontent.com/splashkit/skm/master/install-scripts/skm-install.sh)
```

Restart the terminal, then verify the installation:

```sh
skm
```

Windows users should run installation and build commands from the terminal specified by the SplashKit guide (for example, MSYS2 UCRT64/MINGW64 or WSL).

### 2. Clone the repository

```sh
git clone https://github.com/leongwuiyip/bullet-chaos.git
cd bullet-chaos
```

### 3. Build

From the repository root, compile all source files:

```sh
skm clang++ \
  main.cpp \
  core/game_loop.cpp core/resources.cpp \
  entities/player/player.cpp \
  entities/enemies/enemy_mechanism.cpp \
  entities/npc/npc.cpp \
  mechanics/game_mechanism.cpp \
  ui/game_gui.cpp \
  -o mygame
```

You can use `skm g++` instead if that is the compiler configured for your SplashKit installation.

## Run

Keep the working directory at the repository root so the game can find its audio, CSV, dialogue, and save files.

On macOS, Linux, or WSL with graphical support:

```sh
./mygame
```

On Windows with MSYS2:

```sh
./mygame.exe
```

Press `E` on the title screen, choose a class with `L`, and move into one of the coloured boss gates. The final gate at the top unlocks after bosses 1–3 have been defeated.

## Troubleshooting

### `skm: command not found`

Restart the terminal after installing SplashKit. If the command is still unavailable, follow SplashKit's platform-specific PATH troubleshooting guide.

### Audio or data files cannot be opened

Run the executable from the repository root. The project currently uses relative paths such as `core/sounds/...`, `entities/npc/...`, and `saved_game.txt`.

### The prebuilt executable does not run

The checked-in executable targets Apple Silicon macOS. Compile the project locally using the build command above.

### Loading a save exits or behaves unexpectedly

Start a new game, pause with `Esc`, and press `K` to create a save in the format expected by the current code before attempting to load it with `L`.

### NPC dialogue reports missing files

The current `entities/npc/assets/npc.csv` references dialogue files that are not present in the repository. This does not prevent the main boss-rush loop from running, but those NPCs will not have usable dialogue until the referenced files are added or the CSV paths are updated.

## Current project notes

- Portal definitions are loaded from `core/portal.csv`, but portal traversal is not currently connected to the update loop.
- Builds are performed with a direct compiler command; the repository does not yet include a Makefile or CMake configuration.
- Save data is plain text and is overwritten when `K` is pressed on the pause screen.

## License

No license file is currently included in this repository. Add a license before redistributing or accepting third-party contributions.
