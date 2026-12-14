# IRON TIDE

A 2D run-and-gun campaign in C++17 with raylib. Pixel art at a fixed 480x270
internal resolution, integer-scaled with nearest-neighbour filtering. You start
on a main menu, fight through four jungle/industrial arenas, and clear the game
by destroying all four bosses.

| Menu | Play |
| --- | --- |
| ![Main menu](docs/menu.png) | ![Gameplay](docs/play.png) |

| Controls | Gunship |
| --- | --- |
| ![Controls](docs/controls.png) | ![Gunship](docs/gunship.png) |

| Siege tank | Artillery walker |
| --- | --- |
| ![Tank](docs/tank.png) | ![Walker](docs/walker.png) |

| Final boss | Game over |
| --- | --- |
| ![Mammoth](docs/boss.png) | ![Game over](docs/clear.png) |

More: [settings](docs/settings.png), [pause](docs/pause.png),
[mid-stage](docs/mid.png), [pit](docs/pit.png),
[congratulations](docs/congrats.png).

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

The same table is available in-game under **CONTROLS** on the main menu and in
the pause menu. Gamepad support uses the first connected controller.

## Game

- Six HP segments, brief invulnerability after a hit, coyote time and variable
  jump height.
- Four checkpoints, one before each boss arena.
- Enemies are dormant until the player is close, then activate; enemies you
  have already killed stay dead when you die and respawn at a checkpoint.
- Four boss fights:
  - **Gunship** - hovers, strafes, fires missile volleys and aimed bursts.
  - **Siege tank** - ground pressure, cannon shells, machine-gun bursts and
    shockwave slams.
  - **Artillery walker** - laser sweeps, missile racks and cannon fire.
  - **Iron Mammoth** - the final three-phase mech: shockwaves, missiles,
    bursts and a sweeping laser.
- Defeating a boss opens the next segment and restores two HP. Defeating the
  final boss shows **CONGRATULATIONS!**, then **GAME OVER**, then waits for any
  key.
- Settings (fullscreen, integer scale, screen shake, master/music/SFX volume)
  are persisted in `settings.cfg`.
- The 33 platform surfaces are validated as jump-reachable by
  `tools/make_level.py`.

## Regenerating assets

```powershell
python tools/pixelart.py     # sprites, bosses, tiles, backgrounds, font, logo, effects
python tools/make_level.py   # assets/level.txt + platform reachability check
python tools/fetch_audio.py  # CC0 audio downloads (network required)
```

Art is palette-indexed and generated deterministically so the whole set stays
cohesive. `tools/pixelart.py` is the single source of truth for every sprite.

## Development helpers

```powershell
.\build\game.exe --shot menu
.\build\game.exe --shot settings
.\build\game.exe --shot controls
.\build\game.exe --shot play
.\build\game.exe --shot mid
.\build\game.exe --shot pit
.\build\game.exe --shot pause
.\build\game.exe --shot gunship
.\build\game.exe --shot tank
.\build\game.exe --shot walker
.\build\game.exe --shot boss
.\build\game.exe --shot congrats
.\build\game.exe --shot clear
.\build\game.exe --smoke
```

`--shot` renders one state to `screens/<name>.png` at 3x. `--smoke` runs a
scripted 30-second session, then a campaign test that triggers and defeats all
four bosses, checks the game-over key press, and verifies enemy activation and
death persistence. It exits non-zero on a crash.

## Scope

Included: one continuous stage split into four combat segments, four
checkpoints, three enemy types, four bosses, menu, pause, settings, controls
panel, HUD, game-over sequence, keyboard and gamepad.

Not included: touch controls (the phone app is a remote for the desktop),
separate level select, progression saves, multiplayer.

## Credits

- raylib 5.5 - zlib licence, https://www.raylib.com (vendored under `vendor/`,
  not tracked).
- Sound effects: Juhani Junkala, "The Essential Retro Video Game Sound Effects
  Collection [512 sounds]", CC0, via OpenGameArt and the
  [open-game-sfx-index](https://github.com/Mcamento8/open-game-sfx-index).
- Music: "8-Bit Battle Loop" by Wolfgang_, CC0, via
  [OpenGameArt](https://opengameart.org/content/8-bit-battle-loop).
- All sprites, tiles, backgrounds, font, logo, bosses and effects were generated
  for this project by `tools/pixelart.py`.
