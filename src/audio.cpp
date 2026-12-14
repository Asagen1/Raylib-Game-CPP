#include "audio.hpp"
#include "game.hpp"
#include "paths.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>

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

static const char* BGM_FILES[BgmCount] = {
    "audio/battle_loop.ogg",  // menu
    "audio/bgm_act1.ogg",
    "audio/bgm_act2.ogg",
    "audio/bgm_act3.ogg",
    "audio/bgm_act4.ogg",
    "audio/bgm_act5.ogg",
    "audio/bgm_act6.ogg",
    "audio/bgm_act7.ogg",
};

// Short procedural blips, one timbre per speaking character. Rook sits low and
// flat like a Sans-style voice; the rest vary the waveform and base pitch.
static Sound MakeVoice(float freq, float dur, int shape, float slide, float noise)
{
    const int rate = 22050;
    int frames = (int)(dur * rate);
    Wave w{};
    w.frameCount = (unsigned)frames;
    w.sampleRate = rate;
    w.sampleSize = 16;
    w.channels = 1;
    int16_t* data = (int16_t*)MemAlloc((unsigned)(frames * sizeof(int16_t)));
    unsigned rng = 0x9e3779b9u;

    for (int i = 0; i < frames; i++) {
        float t = (float)i / rate;
        float f = freq * (1.0f + slide * (t / dur));
        float phase = fmodf(t * f, 1.0f);
        float s = 0;
        if (shape == 0) s = phase < 0.5f ? 1.0f : -1.0f;
        else if (shape == 1) s = phase * 2.0f - 1.0f;
        else if (shape == 2) s = 1.0f - 4.0f * fabsf(phase - 0.5f);
        else if (shape == 3) s = phase < 0.3f ? 1.0f : -1.0f;
        else {
            float phase2 = fmodf(t * f * 1.07f, 1.0f);
            s = 0.5f * ((phase < 0.5f ? 1.0f : -1.0f) +
                        (phase2 < 0.5f ? 1.0f : -1.0f));
        }
        rng = rng * 1664525u + 1013904223u;
        float n = ((float)((rng >> 8) & 0xffff) / 32768.0f) - 1.0f;
        float env = expf(-t * 12.0f) * std::min(1.0f, t * 400.0f) * (1.0f - t / dur);
        float sample = (s + n * noise) * env * 0.34f;
        sample = std::clamp(sample, -1.0f, 1.0f);
        data[i] = (int16_t)(sample * 32767.0f);
    }
    w.data = data;
    Sound s = LoadSoundFromWave(w);
    UnloadWave(w);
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

    // Rook, Vale, Mara, Dax, Ilya, Kessler, Warden, Core.
    voice[(int)Voice::Rook] = MakeVoice(105.0f, 0.055f, 0, -0.08f, 0.02f);
    voice[(int)Voice::Vale] = MakeVoice(245.0f, 0.045f, 2, 0.02f, 0.00f);
    voice[(int)Voice::Mara] = MakeVoice(205.0f, 0.050f, 0, -0.05f, 0.01f);
    voice[(int)Voice::Dax] = MakeVoice(82.0f, 0.070f, 1, -0.12f, 0.03f);
    voice[(int)Voice::Ilya] = MakeVoice(300.0f, 0.040f, 3, 0.03f, 0.00f);
    voice[(int)Voice::Kessler] = MakeVoice(64.0f, 0.085f, 0, -0.18f, 0.05f);
    voice[(int)Voice::Warden] = MakeVoice(138.0f, 0.065f, 4, -0.06f, 0.02f);
    voice[(int)Voice::Core] = MakeVoice(92.0f, 0.075f, 1, 0.05f, 0.08f);
    for (Sound& v : voice)
        if (v.frameCount == 0) ok = false;

    for (int i = 0; i < BgmCount; i++) {
        bgm[i] = LoadMusicStream(Asset(BGM_FILES[i]).c_str());
        if (bgm[i].frameCount == 0) {
            TraceLog(LOG_WARNING, "IRON TIDE: missing %s", BGM_FILES[i]);
            ok = false;
        } else {
            bgm[i].looping = true;
        }
    }
    if (bgm[BgmMenu].frameCount > 0) {
        currentBgm = BgmMenu;
        PlayMusicStream(bgm[currentBgm]);
        musicOn = true;
    }
    Apply(s);
    if (!ok) TraceLog(LOG_WARNING, "IRON TIDE: some sounds failed to load; running with the rest");
}

void Audio::Unload()
{
    if (!ready) return;
    for (Music& m : bgm) {
        StopMusicStream(m);
        UnloadMusicStream(m);
    }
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
    for (Sound& v : voice) UnloadSound(v);
    CloseAudioDevice();
    ready = false;
}

void Audio::Apply(const Settings& s)
{
    float master = std::clamp(s.master, 0, 10) / 10.0f;
    masterVol = master;
    sfxVol = master * (std::clamp(s.sfx, 0, 10) / 10.0f);
    musicVol = master * (std::clamp(s.music, 0, 10) / 10.0f);
    if (ready)
        for (Music& m : bgm)
            if (m.frameCount > 0) SetMusicVolume(m, musicVol);
}

void Audio::Play(Sound s, float pitch, float volume)
{
    if (!ready || s.frameCount == 0 || sfxVol <= 0.001f) return;
    SetSoundPitch(s, pitch);
    SetSoundVolume(s, volume * sfxVol);
    PlaySound(s);
}

void Audio::PlayVoice(int id, float pitch, float volume)
{
    if (!ready || id < 0 || id >= 8 || voice[id].frameCount == 0 || sfxVol <= 0.001f) return;
    SetSoundPitch(voice[id], pitch);
    SetSoundVolume(voice[id], volume * sfxVol);
    PlaySound(voice[id]);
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
    if (!ready) return;
    if (musicOn && currentBgm >= 0 && currentBgm < BgmCount &&
        bgm[currentBgm].frameCount > 0)
        StopMusicStream(bgm[currentBgm]);
    musicOn = false;
    currentBgm = -1;
}

void Audio::StartMusic(int track)
{
    if (!ready || track < 0 || track >= BgmCount || bgm[track].frameCount == 0) return;
    if (musicOn && currentBgm == track) return;
    if (musicOn && currentBgm >= 0 && currentBgm < BgmCount)
        StopMusicStream(bgm[currentBgm]);
    currentBgm = track;
    PlayMusicStream(bgm[currentBgm]);
    SetMusicVolume(bgm[currentBgm], musicVol);
    musicOn = true;
}

void Audio::Update()
{
    if (ready && musicOn && currentBgm >= 0 && currentBgm < BgmCount &&
        bgm[currentBgm].frameCount > 0)
        UpdateMusicStream(bgm[currentBgm]);
}
