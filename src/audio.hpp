#pragma once
#include "raylib.h"

struct Settings;

struct Audio {
    bool ready = false;
    Sound shoot{}, enemyShoot{}, explosion{}, explosionBig{}, jump{}, land{}, hit{}, enemyHit{};
    Sound uiMove{}, uiSelect{}, stomp{}, hurt{}, missile{}, clearSfx{}, laser{}, checkpoint{};
    Sound victory{}, lose{};
    Music music{};
    float sfxVol = 1, musicVol = 1, masterVol = 1;
    bool musicOn = false;

    void Load(const Settings& s);
    void Unload();
    void Apply(const Settings& s);
    void Play(Sound s, float pitch = 1.0f, float volume = 1.0f);
    void PlayJingle(Sound s, float volume = 1.0f);
    void StopMusic();
    void StartMusic();
    void Update();
};
