# DumpsterDiver

A 2D digging game written in C++17 with SFML. You play a mouse digging for valuables in a dumpster. Sell what you find, buy upgrades and earn as much as you can before the five minutes run out.

Built by a team of six as the project in the course TDDE71 (Programming and Data Structures) at Linköping University, autumn 2026.

## Features

- Diggable world with carton, plastic and metal blocks, loaded from 30 text-based maps
- Loot to collect, a backpack with limited space and a shop with upgrades
- Tools and power-ups: pickaxe, bombs, coffee (move faster) and beer (dig faster)
- Enemies: cockroaches underground, and a drunk student throwing bottles from above
- A casino where you can bet your earnings on a coin flip
- Highscore list
- Game balance (speeds, prices, damage, seed) set in `resources/data/game_stats.txt`, with no recompiling needed

## My part

I designed the state machine that runs the game and wrote most of the code for:

- The menu system, including the main menu and pause menu
- The shop and casino screens
- The toolbar and tools
- The in-game overlay
- The unit tests for the game states

## Build and run

Requires a C++17 compiler, Make and SFML 2.5 or later (not SFML 3).

```bash
# Ubuntu/Debian
sudo apt install g++ make libsfml-dev

# macOS
brew install sfml@2
```

```bash
make
./play
```

Run it from the root of the repository, since the game loads its files from `resources/`.

## Tests

The unit tests use Catch2, which is included in the repository.

```bash
make test
./test
```

## Controls

| Key | Action |
| --- | --- |
| A / D | Move left / right |
| W / S | Climb or face up / face down |
| Space | Jump |
| G | Use the selected tool |
| 1–5 | Select tool |
| E | Enter the shop or casino |
| Esc | Pause or go back |
| Arrow keys, Enter | Navigate menus |

## Structure

| Folder | Contents |
| --- | --- |
| `src/core` | Game loop and state stack |
| `src/states` | Gameplay, menus, shop and casino |
| `src/objects` | Player, enemies, blocks, items and buildings |
| `src/world` | World and tile map |
| `src/UI` | Overlay and menu background |
| `src/data` | Game settings and highscores |
| `tests` | Unit tests and manual tests |

## Credits

- Font: Press Start 2P, under the SIL Open Font License (`resources/fonts/OFL.txt`)
- Most of the maps, some textures and small parts of the code are AI-generated. These are marked in the commit history.
- The background music is a downloaded clip and is not ours.
