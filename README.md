# IRON TIDE

A one-stage 2D run-and-gun in C++17 with raylib. Pixel art at a fixed
480x270 internal resolution, integer-scaled with nearest-neighbour filtering.
You start on a main menu, fight through a jungle/industrial stage, and clear
the level by destroying the boss mech.

| Menu | Play |
| --- | --- |
| ![Main menu](docs/menu.png) | ![Gameplay](docs/play.png) |

| Boss | Clear |
| --- | --- |
| ![Boss fight](docs/boss.png) | ![Clear](docs/clear.png) |

More: [settings](docs/settings.png), [pause](docs/pause.png),
[mid-stage](docs/mid.png), [pit](docs/pit.png).

## Build

Requirements: Windows, [w64devkit](https://github.com/skeeto/w64devkit)
(g++, cmake, ninja), and Python 3 with Pillow only if you want to regenerate
art.

```powershell
# only needed if vendor/raylib is missing
powershell -ExecutionPolicy Bypass -File tools/fetch_raylib.ps1

cmake -S . -B build -G Ninja
ninja -C build
.\build\game.exe
```

Assets are resolved relative to the executable's folder (or the current
directory), so double-clicking `build\game.exe` works too. Keep the exe inside
the project; `settings.cfg` is written next to `assets/`.

## Controls

| Action | Keyboard | Gamepad |
| --- | --- | --- |
| Move | A / D or Left / Right | D-pad or left stick |
| Jump | Space or Z (hold for height) | A |
| Shoot | J, X, or K | X |
| Aim up | W or Up | D-pad up |
| Pause | Esc or P | Start |
| Menus | Enter / Space, arrows | A, D-pad |

Gamepad support uses the first connected controller.

## Game

- Six HP segments, brief invulnerability after a hit, coyote time and variable
  jump height.
- One continuous stage with two checkpoints, grunts, turrets, and drones.
- The boss has three phases: stomp shockwaves, missile volleys and cannon
  bursts, then a sweeping laser. It must be defeated to clear the level.
- Wordless UI: no tutorial text, no floating status messages. The HUD is HP
  pips and a boss bar; menus are labels only.
- Settings (fullscreen, integer scale, screen shake, master/music/SFX volume)
  are persisted in `settings.cfg`.

## Regenerating assets

```powershell
python tools/pixelart.py     # sprites, tiles, backgrounds, font, logo, effects
python tools/make_level.py   # assets/level.txt
python tools/fetch_audio.py  # CC0 audio downloads (network required)
```

Art is palette-indexed and generated deterministically so the whole set stays
cohesive. `tools/pixelart.py` is the single source of truth for every sprite.

## Development helpers

```powershell
.\build\game.exe --shot menu
.\build\game.exe --shot settings
.\build\game.exe --shot play
.\build\game.exe --shot mid
.\build\game.exe --shot pit
.\build\game.exe --shot pause
.\build\game.exe --shot boss
.\build\game.exe --shot clear
.\build\game.exe --smoke
```

`--shot` renders one state to `screens/<name>.png` at 3x. `--smoke` runs a
scripted 30-second session plus a deterministic boss-death/clear flow and exits
non-zero on a crash.

## Scope

Included: one full stage, two checkpoints, three enemy types, a three-phase
boss, menu, pause, settings, HUD, clear sequence, keyboard and gamepad.

Not included: touch controls (the phone app is a remote for the desktop),
additional levels, progression saves, multiplayer.

## Credits

- raylib 5.5 - zlib licence, https://www.raylib.com (vendored under `vendor/`,
  not tracked).
- Sound effects: Juhani Junkala, "The Essential Retro Video Game Sound Effects
  Collection [512 sounds]", CC0, via OpenGameArt and the
  [open-game-sfx-index](https://github.com/Mcamento8/open-game-sfx-index).
- Music: "8-Bit Battle Loop" by Wolfgang_, CC0, via
  [OpenGameArt](https://opengameart.org/content/8-bit-battle-loop).
- All sprites, tiles, backgrounds, font, logo and effects were generated for
  this project by `tools/pixelart.py`.
