# IRON TIDE: THE SEVENTH WAVE

A seven-act 2D run-and-gun in C++17 with raylib. Pixel art at a fixed 480x270
internal resolution, integer-scaled with nearest-neighbour filtering. Rook
returns to the Meridian atoll to shut down the autonomous war fleet that killed
his squad, and finds the fleet is the only thing holding back what is rising
from the deep.

Every act has its own map. Act I is the shore run; Acts II-V are separate boss
arenas with their own tile theme, platform layout, and sky. Story beats play in
a dialogue box with a 96x103 portrait card, the speaker's name, and their line,
with a short procedural voice blip for each character.

| Menu | Play |
| --- | --- |
| ![Main menu](docs/menu.png) | ![Gameplay](docs/play.png) |

| Dialogue | Act card |
| --- | --- |
| ![Dialogue](docs/talk.png) | ![Act card](docs/act.png) |

### Dialogue portraits

Eight 96x103 portrait cards, one for each speaker. Each card overlaps the left
edge of the dialogue box.

![Portrait cards](docs/portraits.png)

| Controls | Gunship |
| --- | --- |
| ![Controls](docs/controls.png) | ![Gunship](docs/gunship.png) |

| Siege tank | Artillery walker |
| --- | --- |
| ![Tank](docs/tank.png) | ![Walker](docs/walker.png) |

| Iron Mammoth | Congratulations |
| --- | --- |
| ![Mammoth](docs/boss.png) | ![Congratulations](docs/congrats.png) |

| Game over | Defeat |
| --- | --- |
| ![Game over](docs/clear.png) | ![Defeat](docs/lose.png) |

## Build

Requirements: Windows, [w64devkit](https://github.com/skeeto/w64devkit)
(g++, cmake, ninja), and Python 3 with Pillow only if you want to regenerate
art or levels.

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
| Advance dialogue | Enter, Space, J, X, or K | A or X |
| Menus | Enter / Space, arrows | A, D-pad |
| Back | Esc | B |

The same table is available in-game under **CONTROLS** on the main menu and in
the pause menu. The panel closes only on Back.

## Game

- Seven-act campaign across **five hand-built arenas**: **Shorefall**,
  **The Sky Bleeds**, **The Foundry**, **The Long March**, and
  **The Iron Mammoth**. Each act loads its own map and theme. Act VI is the
  victory sequence and Act VII is the epilogue.
- **Act flow:** act card, intro dialogue, play, boss intro dialogue for Acts
  II-V, boss fight, outro dialogue, next act. Dialogue pauses the action and
  advances on Enter, Space, J, X, K, or the gamepad face buttons.
- **Dialogue portraits:** every speaker has a portrait card that overlaps the
  left edge of the dialogue box. Cards exist for Rook, Vale, Mara, Dax, Ilya,
  Kessler, the Warden, and the Core. The speaker name and line shift right to
  clear the card.
- **Three tries per act**, shown as three pips under the HP bar. Losing all six
  HP consumes a try, fades the screen, and restarts the current act at its last
  checkpoint. Losing the third try stops the BGM and shows a defeat screen.
- **Checkpoint-scoped kills:** kills are committed when you reach a checkpoint.
  Enemies killed after that checkpoint come back if you die; enemies killed
  before it stay dead.
- **Solid bosses:** the player is pushed out of a boss body and cannot shoot
  from inside it. Bosses chase in both directions, and their lasers and
  shockwaves fire toward the player's side.
- **Four bosses:** Skua the Gunship, Bulwark the Siege Tank, Lancer the
  Artillery Walker, and the Iron Mammoth. HP is 480 / 640 / 800 / 1000.
- **Distinct arenas:** shore grass and two jump bridges in Act I, a storm-metal
  flight deck in Act II, a concrete foundry with a hazard seam in Act III, a
  stepped causeway in Act IV, and the core fortress with pipe cover in Act V.
  Every platform is checked as jump-reachable by `tools/make_level.py`.
- **Per-act enemy and boss skins:** grunts, turrets, drones, and all four bosses
  use separate palette-swapped PNG sheets per act — shore rust, storm blue,
  foundry ember, drowned teal, and abyssal core. Acts II-V each field a small
  enemy squad alongside their boss.
- Victory and defeat screens keep the frozen battlefield and characters behind
  the text. No gray text boxes; CONGRATULATIONS is large, and both endings have
  dedicated CC0 jingles. The BGM stops for them and restarts at the menu.
- **Per-act BGM:** each act has its own looping track — lonely shore ambience,
  storm action, industrial rhythm, war drums, and the final storm. The menu
  keeps the original battle loop.
- **Voices:** each speaker has a short synthesized blip with its own waveform
  and base pitch. Rook's is low and flat, in the spirit of a Sans-style text
  voice. No voice files are loaded; the blips are generated in
  `src/audio.cpp`.
- Settings (fullscreen, integer scale, screen shake, master/music/SFX volume)
  are persisted in `settings.cfg`.

## Story

**Logline:** A disgraced coastal-defense pilot returns to the atoll that built
him to shut down the autonomous war fleet that killed his squad — and finds the
fleet is the only thing standing between the world and what is rising from the
deep.

| Act | Map | Boss |
| --- | --- | --- |
| I — Shorefall | Shore run to the airfield | — |
| II — The Sky Bleeds | Gunship arena | Skua |
| III — The Foundry | Siege Tank arena | Bulwark |
| IV — The Long March | Artillery Walker arena | Lancer |
| V — The Iron Mammoth | Final arena | Iron Mammoth |
| VI — The Tide Recedes | Victory sequence | — |
| VII — What Rises Next | Epilogue dialogue | — |

The full story bible and the development report live in Google Docs:

- [Iron Tide - Story Bible](https://docs.google.com/document/d/137y0zBgrFVdCnJL4zipMceaBHEs25aoKjbLFgloM0a0/edit)
- [Iron Tide - Development Report](https://docs.google.com/document/d/16k604_Xd2XmG8aQXgIk1igRqvMEbeGPVyt8qA8Lsawc/edit)
- [Iron Tide Drive folder](https://drive.google.com/drive/folders/1kHsJ63stIIG8TOHUgNn9onlotGnK-hRJ)

## Regenerating assets

```powershell
python tools/pixelart.py     # sprites, bosses, tiles, backgrounds, font, logo, effects
python tools/make_level.py   # assets/levels/act1..5.txt + reachability/clipping checks
python tools/fetch_audio.py  # CC0 audio downloads (network required)
```

Art is palette-indexed and generated deterministically so the whole set stays
cohesive. `tools/pixelart.py` is the single source of truth for every sprite.
`tools/make_level.py` is the single source of truth for the five act maps.

## Development helpers

```powershell
.\build\game.exe --shot menu
.\build\game.exe --shot settings
.\build\game.exe --shot controls
.\build\game.exe --shot act
.\build\game.exe --shot talk
.\build\game.exe --shot talk3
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

`--shot` renders one state to `screens/<name>.png` at 3x. `--smoke` runs the
five-arena campaign, checks that each act loads its own theme, kills all four
bosses, verifies the act-card and dialogue chain, checks checkpoint kill memory,
the solid boss body, two-sided shockwaves and lasers, the three-try loss flow,
and controls close-on-back. It exits non-zero on failure.

## Scope

Included: five distinct act maps, per-act BGM, a shore checkpoint, three enemy
types, four bosses, seven narrative acts, a speaker-and-line dialogue box with
per-character voices, menu, pause, settings, controls panel, HUD, tries,
victory and defeat sequences, keyboard and gamepad.

Not included: touch controls (the phone app is a remote for the desktop),
separate level select, progression saves, multiplayer.

## Credits

- raylib 5.5 - zlib licence, https://www.raylib.com (vendored under `vendor/`,
  not tracked).
- Sound effects: Juhani Junkala, "The Essential Retro Video Game Sound Effects
  Collection [512 sounds]", CC0, via OpenGameArt and the
  [open-game-sfx-index](https://github.com/Mcamento8/open-game-sfx-index).
- Music:
  - Menu: "8-Bit Battle Loop" by Wolfgang_, CC0, via
    [OpenGameArt](https://opengameart.org/content/8-bit-battle-loop).
  - Act I: "A Forgotten World" from *Ambience of a Fallen Age* by Umplix, CC0,
    via [OpenGameArt](https://opengameart.org/content/ambience-of-a-fallen-age).
  - Act II: "Energy Storm" by iamoneabe, CC0, via
    [OpenGameArt](https://opengameart.org/content/energy-storm).
  - Act III: "Rhythm Factory" by Zane Little Music, CC0, via
    [OpenGameArt](https://opengameart.org/content/rhythm-factory).
  - Act IV: "Horde War Drums loop" by William Hector, CC0, via
    [OpenGameArt](https://opengameart.org/content/horde-war-drums-loop).
  - Act V: "Eye of the Storm" by Joth, CC0, via
    [OpenGameArt](https://opengameart.org/content/eye-of-the-storm).
- Victory fanfare: "Victory Fanfare" by ARoachIFoundOnMyPillow, CC0, via
  [OpenGameArt](https://opengameart.org/content/victory-fanfare).
- Loss jingle: "Lose Game Short Music Clip" by Robin Lamb, CC0, via
  [OpenGameArt](https://opengameart.org/content/lose-game-short-music-clip).
- All sprites, tiles, backgrounds, font, logo, bosses, effects, level maps, and
  dialogue voice blips were generated for this project. The eight dialogue
  portrait cards are adapted from the project's reference portrait sheet and
  resized to 96x103 with Python.
