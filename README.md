# IRON TIDE: THE SEVENTH WAVE

A seven-act 2D run-and-gun in C++17 with raylib. Pixel art at a fixed 480x270
internal resolution, integer-scaled with nearest-neighbour filtering. Rook
returns to the Meridian atoll to shut down the autonomous war fleet that killed
his squad, and finds the fleet is the only thing holding back what is rising
from the deep.

Every act has its own long scrolling map, tile theme, enemy skins and BGM, and
ends with four gated boss fights: three mini-bosses and one big boss. Story
beats play in a dialogue box with a 96x103 portrait, the speaker's name, and
their line, with a short procedural voice blip for each character.

| Menu | Play |
| --- | --- |
| ![Main menu](docs/menu.png) | ![Gameplay](docs/play.png) |

| Dialogue | Act card |
| --- | --- |
| ![Dialogue](docs/talk.png) | ![Act card](docs/act.png) |

### Dialogue portraits

Eight 96x103 portraits, one per speaker, drawn over the left edge of the
dialogue box. Rook, Vale and Ilya use original sprites drawn by the project
owner. The other five are temporary placeholders until replacement art is
supplied.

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

- **Seven-act campaign across seven hand-built scrolling maps**: **Shorefall**,
  **The Sky Bleeds**, **The Foundry**, **The Long March**, **The Choir of
  Rust**, **The Iron Mammoth**, and **What Rises Next**. Each act loads its own
  long map and tile theme.
- **28 boss fights**: every act has three mini-bosses and one big boss. Bosses
  are gated by arena triggers; the camera locks to the arena and golden
  barriers hold until the boss falls. Boss intros pause the action, and
  checkpoints sit before every one of the 3 mini-bosses and the big boss.
- **Act I — Shorefall:** Old Mule, The Stonemason, Echo Hound, The Listener.
  **Act II — The Sky Bleeds:** Parrot, Rough Draft, Fire Marshal Cinder, Skua.
  **Act III — The Foundry:** Press-9, The Registrar, The Tailor, Bulwark.
  **Act IV — The Long March:** The Ferryman, The Lamplighter, The Quiet Mile,
  Lancer. **Act V — The Choir of Rust:** The Announcer, The Looper, The Cantor,
  The Choir. **Act VI — The Iron Mammoth:** The Archivist, The Mapper, Provost
  Okoro, Iron Mammoth. **Act VII — What Rises Next:** The Hollow Squad, The
  Voice on the Horizon, The Calf, Fair Copy.
- **Boss behaviours:** each boss has its own kit. Highlights include Old
  Mule's delayed aiming, the Stonemason's falling slabs, the Echo Hound
  recording and replaying Rook's shots, the Listener's ghost barrages and
  turning beams, Parrot's spoofed callouts, Rough Draft's late mimicry,
  Cinder's foam and fire lanes, the Lamplighter's lamp beam, the Choir's sound
  waves, and Fair Copy's three-phase mirror patterns.
- **Act flow:** act card, intro dialogue, run and platforming through four boss
  arenas, act outro dialogue, next act. Dialogue pauses the action and advances
  on Enter, Space, J, X, K, or the gamepad face buttons. Act I uses the full
  Act I script from the story bible.
- **Dialogue portraits:** every speaker has a 96x103 portrait drawn over the
  left edge of the dialogue box. The speaker name and line sit to the right.
  Missing portraits are skipped without failing the build or runtime.
- **Three tries per act**, shown as three pips under the HP bar. Losing all six
  HP consumes a try, fades the screen, and restarts at the last checkpoint.
  Losing the third try stops the BGM and shows a defeat screen. A checkpoint is
  placed before each of the three mini-bosses and the big boss.
- **Checkpoint progress:** enemies killed before a checkpoint stay dead; boss
  progress and cleared arenas are committed on defeat, so a death returns you
  to the arena edge you reached, not the start of the act.
- **Solid bosses:** the player is pushed out of a boss body and cannot shoot
  from inside it. Contact damage, shockwaves, beams, lobbed shells, foam, fire
  and falling slabs are all in play.
- **Per-act enemy and boss looks:** grunts, turrets and drones use seven
  palette-swapped skin sets. Skua, Bulwark, Lancer and the Iron Mammoth keep
  their guardian sprites; the other 24 bosses each have a new 2D pixel sprite.
- **Seven tile themes and backgrounds:** shore sunset, storm airfield, foundry
  firelight, drowned causeway, violet cathedral, reliquary ember and the black
  cyan glass of the Flats.
- **Per-act BGM:** seven looping CC0 tracks plus the menu loop. Acts VI and VII
  add dark cavern ambience and cathedral bells.
- **Voices:** each speaker has a short synthesized blip with its own waveform
  and base pitch. Rook's is low and flat, in the spirit of a Sans-style text
  voice. No voice files are loaded; the blips are generated in
  `src/audio.cpp`.
- Settings (fullscreen, integer scale, screen shake, master/music/SFX volume)
  are persisted in `settings.cfg`.

## Story

**Logline:** A disgraced coastal-defense pilot returns to the atoll that built
him to shut down the autonomous war fleet that killed his squad - and finds the
fleet is the only thing standing between the world and what is rising from the
deep.

| Act | Map | Mini-bosses | Big boss |
| --- | --- | --- | --- |
| I - Shorefall | Shore run to Station Hush | Old Mule, The Stonemason, Echo Hound | The Listener |
| II - The Sky Bleeds | Lagoon airfield and refinery | Parrot, Rough Draft, Fire Marshal Cinder | Skua |
| III - The Foundry | Assembly lines and annex | Press-9, The Registrar, The Tailor | Bulwark |
| IV - The Long March | Drowned causeway | The Ferryman, The Lamplighter, The Quiet Mile | Lancer |
| V - The Choir of Rust | The Cathedral | The Announcer, The Looper, The Cantor | The Choir |
| VI - The Iron Mammoth | Reliquary and Hall of Locks | The Archivist, The Mapper, Provost Okoro | Iron Mammoth |
| VII - What Rises Next | The black glass Flats | The Hollow Squad, The Voice on the Horizon, The Calf | Fair Copy |

The full story bible and the development report live in Google Docs:

- [Iron Tide - Story Bible](https://docs.google.com/document/d/137y0zBgrFVdCnJL4zipMceaBHEs25aoKjbLFgloM0a0/edit)
- [Iron Tide - Development Report](https://docs.google.com/document/d/16k604_Xd2XmG8aQXgIk1igRqvMEbeGPVyt8qA8Lsawc/edit)
- [Iron Tide Drive folder](https://drive.google.com/drive/folders/1kHsJ63stIIG8TOHUgNn9onlotGnK-hRJ)

## Regenerating assets

```powershell
python tools/pixelart.py     # sprites, 28 bosses, tiles, backgrounds, font, logo, effects
python tools/make_level.py   # assets/levels/act1..7.txt + reachability/trigger checks
python tools/fetch_audio.py  # CC0 audio downloads (network required)
```

Art is palette-indexed and generated deterministically so the whole set stays
cohesive. `tools/pixelart.py` is the single source of truth for every sprite.
`tools/make_level.py` is the single source of truth for the seven act maps.

## Development helpers

```powershell
.\build\game.exe --shot menu
.\build\game.exe --shot settings
.\build\game.exe --shot controls
.\build\game.exe --shot act
.\build\game.exe --shot talk
.\build\game.exe --shot talkrook
.\build\game.exe --shot talkilya
.\build\game.exe --shot talk3
.\build\game.exe --shot play
.\build\game.exe --shot mid
.\build\game.exe --shot pit
.\build\game.exe --shot pause
.\build\game.exe --shot oldmule
.\build\game.exe --shot stonemason
.\build\game.exe --shot echohound
.\build\game.exe --shot listener
.\build\game.exe --shot parrot
.\build\game.exe --shot roughdraft
.\build\game.exe --shot cinder
.\build\game.exe --shot gunship
.\build\game.exe --shot press9
.\build\game.exe --shot registrar
.\build\game.exe --shot tailor
.\build\game.exe --shot tank
.\build\game.exe --shot ferryman
.\build\game.exe --shot lamplighter
.\build\game.exe --shot quietmile
.\build\game.exe --shot walker
.\build\game.exe --shot announcer
.\build\game.exe --shot looper
.\build\game.exe --shot cantor
.\build\game.exe --shot choir
.\build\game.exe --shot archivist
.\build\game.exe --shot mapper
.\build\game.exe --shot okoro
.\build\game.exe --shot boss
.\build\game.exe --shot hollowsquad
.\build\game.exe --shot voicehorizon
.\build\game.exe --shot calf
.\build\game.exe --shot faircopy
.\build\game.exe --shot congrats
.\build\game.exe --shot clear
.\build\game.exe --shot lose
.\build\game.exe --smoke
```

`--shot` renders one state to `screens/<name>.png` at 3x. `--smoke` runs the
seven-act, 28-boss campaign, checks each act's theme and BGM, boss triggers and
checkpoints, kills every boss in order, checks phase/attack samples for all 28
bosses, the act-card and dialogue chain, boss intro dialogue, checkpoint kill
memory, the solid boss body, two-sided shockwaves and lasers, the three-try
loss flow, and controls close-on-back. It exits non-zero on failure.

## Scope

Included: seven distinct scrolling act maps, per-act BGM, four checkpoints per
act, three enemy types with seven skins each, 28 bosses (21 mini-bosses and 7
big bosses) with unique sprites for new bosses, seven tile themes, the Act I
dialogue script, per-character voices, menu, pause, settings, controls panel,
HUD, tries, victory and defeat sequences, keyboard and gamepad.

Not included: touch controls (the phone app is a remote for the desktop),
separate level select, progression saves, multiplayer, and full dialogue
scripts for Acts II-VII beyond the placeholder lines currently in the build.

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
  - Act VI: "Dark Cavern Ambient" by Paul Wortmann, CC0, via
    [OpenGameArt](https://opengameart.org/content/dark-cavern-ambient).
  - Act VII: "Cathedral in the forest (ambient loop)" by congusbongus, CC0,
    via
    [OpenGameArt](https://opengameart.org/content/cathedral-in-the-forest-ambient-loop).
- Victory fanfare: "Victory Fanfare" by ARoachIFoundOnMyPillow, CC0, via
  [OpenGameArt](https://opengameart.org/content/victory-fanfare).
- Loss jingle: "Lose Game Short Music Clip" by Robin Lamb, CC0, via
  [OpenGameArt](https://opengameart.org/content/lose-game-short-music-clip).
- All sprites, tiles, backgrounds, font, logo, bosses, effects, level maps, and
  dialogue voice blips were generated for this project, except the Rook, Vale,
  and Ilya dialogue portraits, which are original sprites provided by the
  project owner. The Mara, Dax, Kessler, Warden, and Core portraits are
  temporary placeholders from the earlier reference sheet until replacements
  are supplied.
