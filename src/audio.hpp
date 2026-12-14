#pragma once
#include "raylib.h"

struct Settings;

enum BgmTrack {
    BgmMenu = 0,
    BgmAct1,
    BgmAct2,
    BgmAct3,
    BgmAct4,
    BgmAct5,
    BgmAct6,
    BgmAct7,
    BgmCount
};

struct Audio {
    bool ready = false;
    Sound shoot{}, enemyShoot{}, explosion{}, explosionBig{}, jump{}, land{}, hit{}, enemyHit{};
    Sound uiMove{}, uiSelect{}, stomp{}, hurt{}, missile{}, clearSfx{}, laser{}, checkpoint{};
    Sound victory{}, lose{};
    Sound voice[8]{};
    Music bgm[BgmCount]{};
    int currentBgm = BgmMenu;
    float sfxVol = 1, musicVol = 1, masterVol = 1;
    bool musicOn = false;

    void Load(const Settings& s);
    void Unload();
    void Apply(const Settings& s);
    void Play(Sound s, float pitch = 1.0f, float volume = 1.0f);
    void PlayVoice(int id, float pitch = 1.0f, float volume = 0.5f);
    void PlayJingle(Sound s, float volume = 1.0f);
    void StopMusic();
    void StartMusic(int track);
    void Update();
};
