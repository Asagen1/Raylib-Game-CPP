#include "audio.hpp"
#include "game.hpp"
#include "paths.hpp"
#include <algorithm>
#include <cmath>

static Sound LoadSfx(const char* name, bool& ok)
{
    std::string path = Asset(TextFormat("audio/%s.wav", name));
    Sound s = LoadSound(path.c_str());
    if (s.frameCount == 0) {
        TraceLog(LOG_WARNING, "IRON TIDE: missing sound %s.wav", name);
        ok = false;
    }
    return s;
}

static Sound LoadJingle(const char* name, bool& ok)
{
    std::string path = Asset(TextFormat("audio/%s.ogg", name));
    Sound s = LoadSound(path.c_str());
    if (s.frameCount == 0) {
        TraceLog(LOG_WARNING, "IRON TIDE: missing jingle %s.ogg", name);
        ok = false;
    }
    return s;
}

void Audio::Load(const Settings& s)
{
    if (!IsAudioDeviceReady()) InitAudioDevice();
    ready = IsAudioDeviceReady();
    if (!ready) return;

    bool ok = true;
    shoot = LoadSfx("shoot", ok);
    enemyShoot = LoadSfx("enemy_shoot", ok);
    explosion = LoadSfx("explosion", ok);
    explosionBig = LoadSfx("explosion_big", ok);
    jump = LoadSfx("jump", ok);
    land = LoadSfx("land", ok);
    hit = LoadSfx("hit", ok);
    enemyHit = LoadSfx("enemy_hit", ok);
    uiMove = LoadSfx("ui_move", ok);
    uiSelect = LoadSfx("ui_select", ok);
    stomp = LoadSfx("stomp", ok);
    hurt = LoadSfx("hurt", ok);
    missile = LoadSfx("missile", ok);
    clearSfx = LoadSfx("clear", ok);
    laser = LoadSfx("laser", ok);
    checkpoint = LoadSfx("checkpoint", ok);
    victory = LoadJingle("victory", ok);
    lose = LoadJingle("lose", ok);

    music = LoadMusicStream(Asset("audio/battle_loop.ogg").c_str());
    if (music.frameCount == 0) {
        TraceLog(LOG_WARNING, "IRON TIDE: missing battle_loop.ogg");
    } else {
        music.looping = true;
        PlayMusicStream(music);
        musicOn = true;
    }
    Apply(s);
    if (!ok) TraceLog(LOG_WARNING, "IRON TIDE: some sounds failed to load; running with the rest");
}

void Audio::Unload()
{
    if (!ready) return;
    StopMusicStream(music);
    UnloadMusicStream(music);
    UnloadSound(shoot);
    UnloadSound(enemyShoot);
    UnloadSound(explosion);
    UnloadSound(explosionBig);
    UnloadSound(jump);
    UnloadSound(land);
    UnloadSound(hit);
    UnloadSound(enemyHit);
    UnloadSound(uiMove);
    UnloadSound(uiSelect);
    UnloadSound(stomp);
    UnloadSound(hurt);
    UnloadSound(missile);
    UnloadSound(clearSfx);
    UnloadSound(laser);
    UnloadSound(checkpoint);
    UnloadSound(victory);
    UnloadSound(lose);
    CloseAudioDevice();
    ready = false;
}

void Audio::Apply(const Settings& s)
{
    float master = std::clamp(s.master, 0, 10) / 10.0f;
    masterVol = master;
    sfxVol = master * (std::clamp(s.sfx, 0, 10) / 10.0f);
    musicVol = master * (std::clamp(s.music, 0, 10) / 10.0f);
    if (ready && music.frameCount > 0) SetMusicVolume(music, musicVol);
}

void Audio::Play(Sound s, float pitch, float volume)
{
    if (!ready || s.frameCount == 0 || sfxVol <= 0.001f) return;
    SetSoundPitch(s, pitch);
    SetSoundVolume(s, volume * sfxVol);
    PlaySound(s);
}

void Audio::PlayJingle(Sound s, float volume)
{
    if (!ready || s.frameCount == 0 || masterVol <= 0.001f) return;
    SetSoundPitch(s, 1.0f);
    SetSoundVolume(s, volume * masterVol);
    PlaySound(s);
}

void Audio::StopMusic()
{
    if (!ready || !musicOn) return;
    StopMusicStream(music);
    musicOn = false;
}

void Audio::StartMusic()
{
    if (!ready || music.frameCount == 0 || musicOn) return;
    PlayMusicStream(music);
    SetMusicVolume(music, musicVol);
    musicOn = true;
}

void Audio::Update()
{
    if (ready && musicOn && music.frameCount > 0) UpdateMusicStream(music);
}
