# IRON TIDE: THE SEVENTH WAVE

A seven-act 2D run-and-gun in C++17 with raylib. Pixel art at a fixed 480x270
internal resolution, integer-scaled with nearest-neighbour filtering. Rook
returns to the Meridian atoll to shut down the autonomous war fleet that killed
his squad, and finds the fleet is the only thing holding back what is rising
from the deep.

| Menu | Play |
| --- | --- |
| ![Main menu](docs/menu.png) | ![Gameplay](docs/play.png) |

| Controls | Act card |
| --- | --- |
| ![Controls](docs/controls.png) | ![Act card](docs/act.png) |

| Gunship | Siege tank |
| --- | --- |
| ![Gunship](docs/gunship.png) | ![Tank](docs/tank.png) |

| Artillery walker | Iron Mammoth |
| --- | --- |
| ![Walker](docs/walker.png) | ![Mammoth](docs/boss.png) |

| Congratulations | Game over |
| --- | --- |
| ![Congratulations](docs/congrats.png) | ![Game over](docs/clear.png) |

| Defeat |
| --- |
| ![Defeat](docs/lose.png) |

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
| Back | Esc | B |

The same table is available in-game under **CONTROLS** on the main menu and in
the pause menu. The panel closes only on Back.

## Game

- Seven-act campaign: **Shorefall**, **The Sky Bleeds**, **The Foundry**,
  **The Long March**, **The Iron Mammoth**, **The Tide Recedes**, and
  **What Rises Next**. Act cards mark the transitions.
- **Three tries**, shown as three pips under the HP bar. Losing all six HP
  consumes a try, fades the screen, and respawns you at the last checkpoint.
  Losing the third try stops the BGM and shows a defeat screen.
- **Checkpoint-scoped kills:** kills are committed when you reach a checkpoint.
  Enemies killed after that checkpoint come back if you die; enemies killed
  before it stay dead.
- **Boss lockout:** regular enemies stay dormant during a boss fight. The next
  lane cannot shoot you through the arena.
- **Solid bosses:** the player is pushed out of a boss body and cannot shoot
  from inside it. Bosses chase in both directions, and their lasers and
  shockwaves fire toward the player's side.
- **Four bosses:** Gunship, Siege Tank, Artillery Walker, Iron Mammoth. HP is
  480 / 640 / 800 / 1000.
- **Layout:** platforms are high enough to walk under (row 10 or above), ground
  crates were removed, and all 34 surfaces are validated as jump-reachable.
- Victory and defeat screens keep the frozen battlefield and characters behind
  the text. No gray text boxes; CONGRATULATIONS is large, and both endings have
  dedicated CC0 jingles. The BGM stops for them and restarts at the menu.
- Settings (fullscreen, integer scale, screen shake, master/music/SFX volume)
  are persisted in `settings.cfg`.

## Story

**Logline:** A disgraced coastal-defense pilot returns to the atoll that built
him to shut down the autonomous war fleet that killed his squad — and finds the
fleet is the only thing standing between the world and what is rising from the
deep.

| Act | In game | Boss |
| --- | --- | --- |
| I — Shorefall | Start to first arena | — |
| II — The Sky Bleeds | Gunship arena | Gunship |
| III — The Foundry | Tank arena | Siege Tank |
| IV — The Long March | Walker arena | Artillery Walker |
| V — The Iron Mammoth | Final arena | Iron Mammoth |
| VI — The Tide Recedes | Victory sequence | — |
| VII — What Rises Next | Epilogue card | — |

The full story bible and the development report live in Google Docs:

- [IRON TIDE - Story Bible](https://docs.google.com/document/d/137y0zBgrFVdCnJL4zipMceaBHEs25aoKjbLFgloM0a0/edit)
- [IRON TIDE - Development Report](https://docs.google.com/document/d/16k604_Xd2XmG8aQXgIk1igRqvMEbeGPVyt8qA8Lsawc/edit)
- [IRON TIDE Drive folder](https://drive.google.com/drive/folders/1kHsJ63stIIG8TOHUgNn9onlotGnK-hRJ)

## Regenerating assets

```powershell
python tools/pixelart.py     # sprites, bosses, tiles, backgrounds, font, logo, effects
python tools/make_level.py   # assets/level.txt + reachability/clipping checks
python tools/fetch_audio.py  # CC0 audio downloads (network required)
```

Art is palette-indexed and generated deterministically so the whole set stays
cohesive. `tools/pixelart.py` is the single source of truth for every sprite.

## Development helpers

```powershell
.\build\game.exe --shot menu
.\build\game.exe --shot settings
.\build\game.exe --shot controls
.\build\game.exe --shot act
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
.\build\game.exe --shot lose
.\build\game.exe --smoke
```

`--shot` renders one state to `screens/<name>.png` at 3x. `--smoke` runs a
scripted 30-second session, a four-boss campaign test, checkpoint kill memory,
boss lockout, solid boss body, two-sided shockwave and laser checks, the
three-try loss flow, act-card advance, and controls close-on-back. It exits
non-zero on a crash.

## Scope

Included: one continuous stage split into four combat segments, four
checkpoints, three enemy types, four bosses, seven narrative acts, menu, pause,
settings, controls panel, HUD, tries, victory and defeat sequences, keyboard and
gamepad.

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
- Victory fanfare: "Victory Fanfare" by ARoachIFoundOnMyPillow, CC0, via
  [OpenGameArt](https://opengameart.org/content/victory-fanfare).
- Loss jingle: "Lose Game Short Music Clip" by Robin Lamb, CC0, via
  [OpenGameArt](https://opengameart.org/content/lose-game-short-music-clip).
- All sprites, tiles, backgrounds, font, logo, bosses and effects were generated
  for this project by `tools/pixelart.py`.
