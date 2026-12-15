#pragma once
#include "raylib.h"
#include "art.hpp"
#include "audio.hpp"
#include "entities.hpp"
#include "level.hpp"
#include <string>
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
    bool dashPressed = false, switchPressed = false;

    void ClearPressed()
    {
        jumpPressed = shootPressed = leftPressed = rightPressed = false;
        upPressed = downPressed = false;
        pausePressed = confirmPressed = cancelPressed = false;
        dashPressed = switchPressed = false;
    }
};

enum class Scene { Menu, Settings, Controls, Prologue, ActCard, Dialogue, Play, Pause, Clear, Results };
enum class BulletKind { Player, Enemy, Missile, Shockwave };
enum class Voice { Rook, Vale, Mara, Dax, Ilya, Kessler, Warden, Core };

struct DialogueLine {
    const char* speaker;
    Voice voice;
    const char* text;
};

struct Bullet {
    Vector2 pos{}, vel{};
    float life = 3, gravity = 0;
    int damage = 1;
    BulletKind kind = BulletKind::Enemy;
    bool fromPlayer = false;
    int pierce = 0, style = 0, lastEnemyId = -1;
    bool hitBoss = false;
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

struct ShotRecord {
    Vector2 pos{}, vel{};
    float age = 0;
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
    std::vector<Hazard> hazards;
    std::vector<ShotRecord> shotHistory;
    std::vector<Prop> props;
    std::vector<Pickup> pickups;

    float camX = 0, shake = 0, timer = 0, fade = 0, clearTimer = 0;
    int menuIndex = 0, settingsIndex = 0;
    int bossesBeaten = 0, bossesBeatenCommitted = 0;
    int tries = 3, maxTries = 3;
    float actTime = 0;
    int actDeaths = 0, score = 0;
    float noticeT = 0, weaponLabelT = 0;
    std::string notice;
    int resultsAct = 0, resultsNextAct = 0;
    bool bossRush = false, rushPending = false, bossRushComplete = false;
    int bossRushIndex = 0;
    float bossRushTime = 0, rushDelay = 0;
    float arenaStart = 0;
    bool bossFight = false, quit = false, displayDirty = false;
    bool victory = false, skipActCards = false, skipStory = false;
    int actIndex = 0;
    float actTimer = 0, prologueT = 0;
    Scene actNext = Scene::Play;
    Input input;
    Vector2 checkpoint{};
    size_t nextCheckpoint = 0;
    std::vector<char> enemyDead;
    std::vector<char> enemyDeadCommitted;
    bool checkpointTalkPlayed = false;

    std::vector<DialogueLine> dialogueLines;
    std::vector<std::string> dialogueWrapped;
    int dialogueIndex = 0, dialogueLength = 0, dialogueVoiced = 0;
    float dialogueChars = 0, dialogueDelay = 0;
    Scene dialogueNext = Scene::Play;
    int pendingBossIndex = -1;
    int pendingAct = 0;

    bool Init();
    void Shutdown();
    void StartGame();
    void StartPrologue();
    void FinishPrologue();
    void StartBossRush();
    void BeginBossRushFight(int idx);
    void BeginAct(int act);
    void StartBossFight(int bossIndex);
    void BuildEnemies();
    void Respawn();
    void Update(float dt, Input in);
    void Draw();

    void UpdateMenu(float dt, Input& in);
    void UpdateSettings(float dt, Input& in);
    void UpdateControls(float dt, Input& in);
    void UpdatePrologue(float dt, Input& in);
    void UpdateActCard(float dt);
    void UpdatePlay(float dt, Input& in);
    void UpdatePause(float dt, Input& in);
    void UpdateClear(float dt);
    void UpdateResults(float dt, Input& in);
    void UpdateDialogue(float dt, Input& in);
    void DrawMenu();
    void DrawSettings();
    void DrawControls();
    void DrawPrologue();
    void DrawActCard();
    void DrawPlay();
    void DrawPause();
    void DrawClear();
    void DrawResults();
    void DrawDialogue();
    void DrawWorld();
    void DrawHud();
    void ShowActCard(int act, Scene next);
    void LoseGame();
    void KillPlayer();
    void OnBossDefeated();
    bool OnBossPhase(int phase);
    void UpdateHazards(float dt);
    void DrawHazards();
    void AddSlab(float x, float w, float delay);
    void AddFoam(float x, float w, float life);
    void AddFire(float x, float w, float life);
    void BuildProps();
    void DamageProp(int index, int dmg);
    void SpawnPickup(Vector2 pos, bool health);
    void GiveSalvage();
    void ShowNotice(const char* text, float time = 2.0f);

    void StartDialogue(const std::vector<DialogueLine>& lines, Scene next);
    void PrepareDialogueLine();
    void FinishDialogue();

    void SpawnBullet(Vector2 pos, Vector2 vel, int damage, BulletKind kind, bool fromPlayer, float gravity = 0, int pierce = 0, int style = 0);
    void SpawnBoom(Vector2 pos, float scale = 1, bool flash = false);
    void SpawnBurst(Vector2 pos, Color c, int count, float speed, float gravity = 400);
    void DamagePlayer(int dmg);
    void ResetBoss();
    void SaveSettings();
    void LoadSettings();
    void ApplyDisplay();
    void ChangeVolume(int index, int delta);
};

std::vector<DialogueLine> ActIntroLines(int act);
std::vector<DialogueLine> BossIntroLines(int act, int slot);
std::vector<DialogueLine> BossOutroLines(int act, int slot);
std::vector<DialogueLine> BossPhaseLines(int act, int slot, int phase);
std::vector<DialogueLine> CheckpointLines(int act, int index);
std::vector<DialogueLine> ActOutroLines(int act);
std::vector<DialogueLine> VictoryLines();
std::vector<DialogueLine> EpilogueLines();
