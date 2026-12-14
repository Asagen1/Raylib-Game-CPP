"""Downloads the CC0 sound set used by IRON TIDE into assets/audio."""
import json
import os
import urllib.parse
import urllib.request

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, "assets", "audio")
INDEX = "https://raw.githubusercontent.com/Mcamento8/open-game-sfx-index/main/index.json"

# logical name -> exact title in the CC0 index (Juhani Junkala 512 retro pack)
PICKS = {
    "shoot": "sfx wpn machinegun loop1",
    "enemy_shoot": "sfx wpn laser8",
    "explosion": "sfx exp medium2",
    "explosion_big": "sfx exp long2",
    "jump": "sfx movement jump2",
    "land": "sfx movement jump10 landing",
    "hit": "sfx damage hit2",
    "enemy_hit": "sfx sounds impact3",
    "ui_move": "sfx menu move1",
    "ui_select": "sfx menu select1",
    "stomp": "sfx sounds impact9",
    "hurt": "sfx damage hit5",
    "missile": "sfx wpn missilelaunch",
    "clear": "sfx sounds powerup12",
    "laser": "sfx wpn laser5",
    "checkpoint": "sfx sounds powerup5",
}

MENU_MUSIC = "https://opengameart.org/sites/default/files/8BitBattleLoop.ogg"

# CC0 OpenGameArt loops, one per act. Source pages are listed in README credits.
BGM = {
    "bgm_act1": "https://opengameart.org/sites/default/files/audio_preview/a_forgotten_world-mp3_0.mp3.ogg",
    "bgm_act2": "https://opengameart.org/sites/default/files/audio_preview/energystorm.mp3.ogg",
    "bgm_act3": "https://opengameart.org/sites/default/files/audio_preview/rhythm_factory.mp3.ogg",
    "bgm_act4": "https://opengameart.org/sites/default/files/audio_preview/horde_war_drums_by_william_hector.wav.ogg",
    "bgm_act5": "https://opengameart.org/sites/default/files/audio_preview/Eye%20of%20the%20Storm.mp3.ogg",
    "bgm_act6": "https://opengameart.org/sites/default/files/dark_cavern_ambient_002.ogg",
    "bgm_act7": "https://opengameart.org/sites/default/files/forest_2_0.ogg",
}

JINGLES = {
    "victory": "https://opengameart.org/sites/default/files/fanfare1_0.ogg",
    "lose": "https://opengameart.org/sites/default/files/losegamemusic.ogg",
}


def fetch(url, path):
    req = urllib.request.Request(url, headers={"User-Agent": "Mozilla/5.0"})
    with urllib.request.urlopen(req) as r, open(path, "wb") as f:
        f.write(r.read())


def main():
    os.makedirs(OUT, exist_ok=True)
    idx = json.load(urllib.request.urlopen(INDEX))
    by_title = {s["title"].lower(): s for s in idx["sounds"]}
    for name, title in PICKS.items():
        s = by_title.get(title.lower())
        if not s:
            print("missing:", title)
            continue
        url = s.get("download_url_wav") or s.get("download_url_ogg")
        ext = os.path.splitext(urllib.parse.urlparse(url).path)[1]
        path = os.path.join(OUT, name + ext)
        fetch(url, path)
        print("ok", name, os.path.getsize(path))
    fetch(MENU_MUSIC, os.path.join(OUT, "battle_loop.ogg"))
    print("ok battle_loop", os.path.getsize(os.path.join(OUT, "battle_loop.ogg")))
    for name, url in BGM.items():
        path = os.path.join(OUT, name + ".ogg")
        fetch(url, path)
        print("ok", name, os.path.getsize(path))
    for name, url in JINGLES.items():
        path = os.path.join(OUT, name + ".ogg")
        fetch(url, path)
        print("ok", name, os.path.getsize(path))


if __name__ == "__main__":
    main()
