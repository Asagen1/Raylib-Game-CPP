#pragma once
#include "raylib.h"
#include "art.hpp"
#include "audio.hpp"
#include "entities.hpp"
#include "level.hpp"
#include <vector>

constexpr float VW = 480.0f;
constexpr float VH = 270.0f;
constexpr float TILE = 16.0f;

struct Settings {
    bool fullscreen = false;
    int scale = 3;  // 0 = auto
    bool shake = true;
    int master = 8, music = 7, sfx = 8;
};

struct Input {
    bool left = false, right = false, up = false, down = false;
    bool jump = false, jumpPressed = false;
    bool shoot = false, shootPressed = false;
    bool leftPressed = false, rightPressed = false;
    bool upPressed = false, downPressed = false;
    bool pausePressed = false, confirmPressed = false, cancelPressed = false;

    void ClearPressed()
    {
        jumpPressed = shootPressed = leftPressed = rightPressed = false;
        upPressed = downPressed = false;
        pausePressed = confirmPressed = cancelPressed = false;
    }
};

enum class Scene { Menu, Settings, Controls, ActCard, Play, Pause, Clear };
enum class BulletKind { Player, Enemy, Missile, Shockwave };

struct Bullet {
    Vector2 pos{}, vel{};
    float life = 3, gravity = 0;
    int damage = 1;
    BulletKind kind = BulletKind::Enemy;
    bool fromPlayer = false;
};

struct Particle {
    Vector2 pos{}, vel{};
    float life = 0.4f, maxLife = 0.4f, size = 2, gravity = 0;
    Color color{255, 255, 255, 255};
};

struct Boom {
    Vector2 pos{};
    float t = 0, duration = 0.45f, scale = 1;
    bool flash = false;
};

struct Game {
    Art art;
    Audio audio;
    Settings settings;
    Level level;
    Scene scene = Scene::Menu;
    Scene settingsReturn = Scene::Menu;
    Scene controlsReturn = Scene::Menu;

    Player player;
    Boss boss;
    std::vector<Enemy> enemies;
    std::vector<Bullet> bullets;
    std::vector<Particle> particles;
    std::vector<Boom> booms;

    float camX = 0, shake = 0, timer = 0, fade = 0, clearTimer = 0;
    int menuIndex = 0, settingsIndex = 0;
    int bossDefeated = 0;
    int tries = 3, maxTries = 3;
    float arenaStart = 0;
    bool bossFight = false, quit = false, displayDirty = false;
    bool victory = false, skipActCards = false;
    int actIndex = 0;
    float actTimer = 0;
    Scene actNext = Scene::Play;
    Input input;
    Vector2 checkpoint{};
    size_t nextCheckpoint = 0;
    std::vector<char> enemyDead;
    std::vector<char> enemyDeadCommitted;

    bool Init();
    void Shutdown();
    void StartGame();
    void BuildEnemies();
    void Respawn();
    void Update(float dt, Input in);
    void Draw();

    void UpdateMenu(float dt, Input& in);
    void UpdateSettings(float dt, Input& in);
    void UpdateControls(float dt, Input& in);
    void UpdateActCard(float dt);
    void UpdatePlay(float dt, Input& in);
    void UpdatePause(float dt, Input& in);
    void UpdateClear(float dt);
    void DrawMenu();
    void DrawSettings();
    void DrawControls();
    void DrawActCard();
    void DrawPlay();
    void DrawPause();
    void DrawClear();
    void DrawWorld();
    void DrawHud();
    void ShowActCard(int act, Scene next);
    void LoseGame();
    void KillPlayer();
    void OnBossDefeated();

    void SpawnBullet(Vector2 pos, Vector2 vel, int damage, BulletKind kind, bool fromPlayer, float gravity = 0);
    void SpawnBoom(Vector2 pos, float scale = 1, bool flash = false);
    void SpawnBurst(Vector2 pos, Color c, int count, float speed, float gravity = 400);
    void DamagePlayer(int dmg);
    void ResetBoss();
    void SaveSettings();
    void LoadSettings();
    void ApplyDisplay();
    void ChangeVolume(int index, int delta);
};
