#include "game.hpp"
#include "ui.hpp"
#include "paths.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>

static const Color ACCENT = {242, 193, 78, 255};

static const char* ACT_NUMBERS[8] = {"", "I", "II", "III", "IV", "V", "VI", "VII"};
static const char* ACT_TITLES[8] = {"", "SHOREFALL", "THE SKY BLEEDS", "THE FOUNDRY",
                                    "THE LONG MARCH", "THE CHOIR OF RUST",
                                    "THE IRON MAMMOTH", "WHAT RISES NEXT"};
static const char* ACT_LEVELS[8] = {"", "levels/act1.txt", "levels/act2.txt",
                                    "levels/act3.txt", "levels/act4.txt",
                                    "levels/act5.txt", "levels/act6.txt",
                                    "levels/act7.txt"};
static const int ACT_THEMES[8] = {0, 0, 1, 2, 3, 4, 5, 6};

static float Clampf(float v, float lo, float hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

static int EnemyTotal(const Level& l)
{
    return (int)(l.grunts.size() + l.turrets.size() + l.drones.size());
}

bool Game::Init()
{
    LoadSettings();
    if (!art.Load()) {
        TraceLog(LOG_ERROR, "IRON TIDE: art missing, run tools/pixelart.py");
        return false;
    }
    audio.Load(settings);
    if (!level.Load(Asset(ACT_LEVELS[1]).c_str(), ACT_THEMES[1])) {
        TraceLog(LOG_ERROR, "IRON TIDE: act1 level missing, run tools/make_level.py");
        return false;
    }
    SetRandomSeed((unsigned)GetTime());
    checkpoint = level.spawn;
    enemyDead.assign(EnemyTotal(level), 0);
    enemyDeadCommitted.assign(EnemyTotal(level), 0);
    bossesBeaten = 0;
    bossesBeatenCommitted = 0;
    arenaStart = 0;
    tries = maxTries;
    victory = false;
    hazards.clear();
    shotHistory.clear();
    player.Reset(level.spawn);
    BuildEnemies();
    ResetBoss();
    scene = Scene::Menu;
    timer = 0;
    if (settings.fullscreen || settings.scale != 3) ApplyDisplay();
    return true;
}

void Game::Shutdown()
{
    audio.Unload();
    art.Unload();
}

void Game::LoadSettings()
{
    std::ifstream f(SettingsPath());
    std::string line;
    while (std::getline(f, line)) {
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string k = line.substr(0, eq);
        int v = std::atoi(line.substr(eq + 1).c_str());
        if (k == "fullscreen") settings.fullscreen = v != 0;
        else if (k == "scale") settings.scale = v;
        else if (k == "shake") settings.shake = v != 0;
        else if (k == "master") settings.master = v;
        else if (k == "music") settings.music = v;
        else if (k == "sfx") settings.sfx = v;
    }
    settings.scale = settings.scale == 2 || settings.scale == 3 || settings.scale == 4 ? settings.scale : 0;
    settings.master = std::clamp(settings.master, 0, 10);
    settings.music = std::clamp(settings.music, 0, 10);
    settings.sfx = std::clamp(settings.sfx, 0, 10);
}

void Game::SaveSettings()
{
    std::ofstream f(SettingsPath());
    f << "fullscreen=" << (settings.fullscreen ? 1 : 0) << "\n";
    f << "scale=" << settings.scale << "\n";
    f << "shake=" << (settings.shake ? 1 : 0) << "\n";
    f << "master=" << settings.master << "\n";
    f << "music=" << settings.music << "\n";
    f << "sfx=" << settings.sfx << "\n";
}

void Game::ApplyDisplay()
{
    if (settings.fullscreen) {
        if (!IsWindowFullscreen()) ToggleFullscreen();
    } else {
        if (IsWindowFullscreen()) ToggleFullscreen();
        int s = settings.scale;
        if (s == 0) {
            int mw = GetMonitorWidth(GetCurrentMonitor());
            int mh = GetMonitorHeight(GetCurrentMonitor());
            s = std::min(mw / (int)VW, mh / (int)VH);
            s = std::clamp(s, 1, 4);
        }
        SetWindowSize((int)VW * s, (int)VH * s);
    }
}

void Game::StartGame()
{
    victory = false;
    bossRush = false;
    bossRushComplete = false;
    rushPending = false;
    tries = maxTries;
    hazards.clear();
    shotHistory.clear();
    player.weapon = 0;
    player.unlocked[0] = true;
    player.unlocked[1] = false;
    player.unlocked[2] = false;
    score = 0;
    noticeT = 0;
    BeginAct(1);
}

void Game::ShowNotice(const char* text, float time)
{
    notice = text ? text : "";
    noticeT = time;
}

void Game::StartBossRush()
{
    victory = false;
    bossRush = true;
    bossRushComplete = false;
    rushPending = false;
    bossRushIndex = 0;
    bossRushTime = 0;
    tries = maxTries;
    score = 0;
    player.weapon = 0;
    player.unlocked[0] = true;
    player.unlocked[1] = false;
    player.unlocked[2] = false;
    BeginBossRushFight(0);
}

void Game::BeginBossRushFight(int idx)
{
    if (idx < 0 || idx >= BOSS_COUNT) return;
    bossRushIndex = idx;
    int act = idx / BOSSES_PER_ACT + 1;
    int slot = idx % BOSSES_PER_ACT;
    actIndex = act;
    victory = false;
    bossFight = false;
    arenaStart = 0;
    pendingBossIndex = -1;
    pendingAct = 0;
    bullets.clear();
    particles.clear();
    booms.clear();
    hazards.clear();
    shotHistory.clear();
    pickups.clear();
    if (!level.Load(Asset(ACT_LEVELS[act]).c_str(), ACT_THEMES[act])) {
        quit = true;
        return;
    }
    enemies.clear();
    enemyDead.clear();
    enemyDeadCommitted.clear();
    bossesBeaten = slot;
    bossesBeatenCommitted = slot;
    Vector2 bp = {level.bossTriggers[slot].x - 8.0f, 224.0f};
    player.Reset({bp.x + 72.0f, 224.0f});
    player.invuln = 1.6f;
    camX = std::max(0.0f, bp.x);
    shake = 0;
    fade = 1;
    clearTimer = 0;
    audio.StartMusic(BgmTrack(act));
    BuildProps();
    StartBossFight(idx);
    ShowNotice(GetBossDef((BossId)idx).name, 1.6f);
}

void Game::BeginAct(int act)
{
    act = std::clamp(act, 1, ACT_COUNT);
    actIndex = act;
    tries = maxTries;
    victory = false;
    bossRush = false;
    bossRushComplete = false;
    rushPending = false;
    bossFight = false;
    arenaStart = 0;
    checkpointTalkPlayed = false;
    pendingBossIndex = -1;
    pendingAct = 0;
    actTime = 0;
    actDeaths = 0;
    bullets.clear();
    particles.clear();
    booms.clear();
    hazards.clear();
    shotHistory.clear();
    props.clear();
    pickups.clear();
    dialogueLines.clear();
    dialogueWrapped.clear();
    dialogueIndex = 0;
    dialogueChars = 0;
    dialogueVoiced = 0;
    dialogueLength = 0;

    if (!level.Load(Asset(ACT_LEVELS[act]).c_str(), ACT_THEMES[act])) {
        TraceLog(LOG_ERROR, "IRON TIDE: %s missing, run tools/make_level.py", ACT_LEVELS[act]);
        quit = true;
        return;
    }

    checkpoint = level.spawn;
    nextCheckpoint = 0;
    enemyDead.assign(EnemyTotal(level), 0);
    enemyDeadCommitted.assign(EnemyTotal(level), 0);
    bossesBeaten = 0;
    bossesBeatenCommitted = 0;
    player.Reset(level.spawn);
    player.invuln = 1.0f;
    BuildEnemies();
    BuildProps();
    ResetBoss();
    camX = Clampf(level.spawn.x - VW * 0.4f, 0, std::max(0.0f, level.w * TILE - VW));
    shake = 0;
    fade = 1;
    clearTimer = 0;
    audio.StartMusic(BgmTrack(act));

    if (skipStory) {
        scene = Scene::Play;
        return;
    }

    StartDialogue(ActIntroLines(act), Scene::Play);
    ShowActCard(act, Scene::Dialogue);
}

void Game::StartBossFight(int bossIndex)
{
    if (bossIndex < 0 || bossIndex >= BOSS_COUNT) return;
    int act = bossIndex / BOSSES_PER_ACT + 1;
    int slot = bossIndex % BOSSES_PER_ACT;
    if (act != actIndex || slot != bossesBeaten) return;
    if (slot >= (int)level.bossTriggers.size()) return;
    arenaStart = std::max(0.0f, level.bossTriggers[slot].x - 8.0f);
    boss.Reset((BossId)bossIndex, arenaStart);
    bossFight = true;
    pendingBossIndex = -1;
    hazards.clear();
    shotHistory.clear();
    shake = 6;
    audio.Play(audio.stomp, 0.7f, 0.6f);
    SpawnBurst({boss.pos.x, boss.pos.y - 60}, {200, 190, 170, 255}, 22, 180, 220);
    bullets.erase(std::remove_if(bullets.begin(), bullets.end(),
                                 [](const Bullet& b) { return !b.fromPlayer; }),
                  bullets.end());
}

void Game::BuildEnemies()
{
    enemies.clear();
    int total = EnemyTotal(level);
    if ((int)enemyDead.size() < total) enemyDead.resize(total, 0);

    int id = 0;
    auto add = [&](EnemyType type, Vector2 p, float hp, float timer) {
        int myId = id++;
        if (myId < (int)enemyDead.size() && enemyDead[myId]) return;
        Enemy e;
        e.type = type;
        e.pos = e.origin = p;
        e.hp = hp;
        e.id = myId;
        e.timer = timer;
        e.anim = GetRandomValue(0, 100) / 100.0f;
        e.active = false;
        enemies.push_back(e);
    };

    for (auto& p : level.grunts)
        add(EnemyType::Grunt, p, 30, 0.7f + GetRandomValue(0, 60) / 100.0f);
    for (auto& p : level.turrets)
        add(EnemyType::Turret, p, 40, 1.2f);
    for (auto& p : level.drones)
        add(EnemyType::Drone, p, 20, 1.4f);
}

void Game::ResetBoss()
{
    boss = Boss{};
    boss.active = false;
    boss.dying = false;
    boss.dead = false;
}

void Game::Respawn()
{
    if (bossRush) {
        bullets.clear();
        particles.clear();
        booms.clear();
        hazards.clear();
        shotHistory.clear();
        pickups.clear();
        player.Reset({arenaStart + 72.0f, 224.0f});
        player.invuln = 2.0f;
        scene = Scene::Play;
        fade = 1;
        bossFight = false;
        BeginBossRushFight(bossRushIndex);
        return;
    }
    bullets.clear();
    particles.clear();
    booms.clear();
    hazards.clear();
    shotHistory.clear();
    pickups.clear();
    enemyDead = enemyDeadCommitted;
    BuildEnemies();
    BuildProps();
    ResetBoss();
    bossFight = false;
    arenaStart = 0;
    bossesBeaten = bossesBeatenCommitted;
    player.Reset(checkpoint);
    player.invuln = 2.0f;
    camX = Clampf(checkpoint.x - VW * 0.4f, 0, std::max(0.0f, level.w * TILE - VW));
    scene = Scene::Play;
    fade = 1;
    audio.StartMusic(BgmTrack(actIndex));
}

void Game::Update(float dt, Input in)
{
    input = in;
    timer += dt;
    if (fade > 0) fade = std::fmax(0.0f, fade - dt * 3.0f);

    switch (scene) {
        case Scene::Menu: UpdateMenu(dt, in); break;
        case Scene::Settings: UpdateSettings(dt, in); break;
        case Scene::Controls: UpdateControls(dt, in); break;
        case Scene::ActCard: UpdateActCard(dt); break;
        case Scene::Dialogue: UpdateDialogue(dt, in); break;
        case Scene::Play: UpdatePlay(dt, in); break;
        case Scene::Pause: UpdatePause(dt, in); break;
        case Scene::Clear: UpdateClear(dt); break;
        case Scene::Results: UpdateResults(dt, in); break;
    }

    if (displayDirty) {
        ApplyDisplay();
        displayDirty = false;
    }
}

void Game::UpdateMenu(float, Input& in)
{
    if (in.upPressed) {
        menuIndex = (menuIndex + 4) % 5;
        audio.Play(audio.uiMove, 1.0f, 0.6f);
    }
    if (in.downPressed) {
        menuIndex = (menuIndex + 1) % 5;
        audio.Play(audio.uiMove, 1.0f, 0.6f);
    }
    if (in.confirmPressed) {
        audio.Play(audio.uiSelect, 1.0f, 0.7f);
        if (menuIndex == 0) StartGame();
        else if (menuIndex == 1) StartBossRush();
        else if (menuIndex == 2) {
            settingsReturn = Scene::Menu;
            settingsIndex = 0;
            scene = Scene::Settings;
        } else if (menuIndex == 3) {
            controlsReturn = Scene::Menu;
            scene = Scene::Controls;
        } else {
            quit = true;
        }
    }
}

void Game::UpdateControls(float, Input& in)
{
    if (!in.cancelPressed) return;
    audio.Play(audio.uiSelect, 0.9f, 0.6f);
    scene = controlsReturn;
}

void Game::ShowActCard(int act, Scene next)
{
    actIndex = act;
    actNext = next;
    actTimer = 3.0f;
    if (skipStory) {
        scene = next;
        if (next == Scene::Menu) {
            menuIndex = 0;
            timer = 0;
            audio.StartMusic(BgmMenu);
        }
        return;
    }
    if (skipActCards) {
        scene = next;
        return;
    }
    scene = Scene::ActCard;
}

void Game::UpdateActCard(float dt)
{
    actTimer -= dt;
    if (actTimer > 0) return;
    scene = actNext;
    if (actNext == Scene::Menu) {
        menuIndex = 0;
        timer = 0;
        audio.StartMusic(BgmMenu);
    }
}

void Game::ChangeVolume(int index, int delta)
{
    int* v = index == 0 ? &settings.master : (index == 1 ? &settings.music : &settings.sfx);
    *v = std::clamp(*v + delta, 0, 10);
    audio.Apply(settings);
}

void Game::UpdateSettings(float, Input& in)
{
    if (in.cancelPressed) {
        audio.Play(audio.uiSelect, 0.9f, 0.6f);
        scene = settingsReturn;
        return;
    }
    if (in.upPressed) {
        settingsIndex = (settingsIndex + 6) % 7;
        audio.Play(audio.uiMove, 1.0f, 0.6f);
    }
    if (in.downPressed) {
        settingsIndex = (settingsIndex + 1) % 7;
        audio.Play(audio.uiMove, 1.0f, 0.6f);
    }

    bool changed = false;
    int delta = (in.rightPressed ? 1 : 0) - (in.leftPressed ? 1 : 0);
    if (delta != 0) {
        if (settingsIndex == 0) {
            settings.fullscreen = !settings.fullscreen;
            displayDirty = true;
            changed = true;
        } else if (settingsIndex == 1) {
            const int vals[4] = {2, 3, 4, 0};
            int idx = 0;
            for (int i = 0; i < 4; i++) if (vals[i] == settings.scale) idx = i;
            idx = (idx + (delta > 0 ? 1 : 3)) % 4;
            settings.scale = vals[idx];
            displayDirty = true;
            changed = true;
        } else if (settingsIndex == 2) {
            settings.shake = !settings.shake;
            changed = true;
        } else if (settingsIndex >= 3 && settingsIndex <= 5) {
            ChangeVolume(settingsIndex - 3, delta);
            changed = true;
        }
    }

    if (in.confirmPressed) {
        if (settingsIndex == 6) {
            audio.Play(audio.uiSelect, 1.0f, 0.7f);
            scene = settingsReturn;
            return;
        }
        if (settingsIndex == 0) {
            settings.fullscreen = !settings.fullscreen;
            displayDirty = true;
            changed = true;
        } else if (settingsIndex == 1) {
            const int vals[4] = {2, 3, 4, 0};
            int idx = 0;
            for (int i = 0; i < 4; i++) if (vals[i] == settings.scale) idx = i;
            settings.scale = vals[(idx + 1) % 4];
            displayDirty = true;
            changed = true;
        } else if (settingsIndex == 2) {
            settings.shake = !settings.shake;
            changed = true;
        }
    }

    if (changed) {
        audio.Play(audio.uiMove, 1.1f, 0.5f);
        audio.Apply(settings);
        SaveSettings();
    }
}

void Game::SpawnBullet(Vector2 pos, Vector2 vel, int damage, BulletKind kind, bool fromPlayer, float gravity, int pierce, int style)
{
    Bullet b;
    b.pos = pos;
    b.vel = vel;
    b.damage = damage;
    b.kind = kind;
    b.fromPlayer = fromPlayer;
    b.gravity = gravity;
    b.pierce = pierce;
    b.style = style;
    b.life = kind == BulletKind::Shockwave ? 2.4f : 3.0f;
    bullets.push_back(b);
    if (fromPlayer && boss.active && !boss.dying) {
        ShotRecord r;
        r.pos = pos;
        r.vel = vel;
        r.age = 0;
        shotHistory.push_back(r);
        if (shotHistory.size() > 48) shotHistory.erase(shotHistory.begin());
    }
}

void Game::SpawnBoom(Vector2 pos, float scale, bool flash)
{
    Boom b;
    b.pos = pos;
    b.scale = scale;
    b.flash = flash;
    b.duration = flash ? 0.09f : 0.48f;
    booms.push_back(b);
}

void Game::SpawnBurst(Vector2 pos, Color c, int count, float speed, float gravity)
{
    for (int i = 0; i < count; i++) {
        float a = GetRandomValue(0, 359) * DEG2RAD;
        float s = speed * (0.35f + GetRandomValue(0, 100) / 140.0f);
        Particle p;
        p.pos = pos;
        p.vel = {cosf(a) * s, sinf(a) * s};
        p.maxLife = p.life = 0.22f + GetRandomValue(0, 40) / 100.0f;
        p.size = (float)GetRandomValue(2, 3);
        p.gravity = gravity;
        p.color = c;
        particles.push_back(p);
    }
}

void Game::DamagePlayer(int dmg)
{
    if (player.dead || player.invuln > 0) return;
    player.hp -= dmg;
    player.invuln = 1.35f;
    shake = std::fmax(shake, 5.0f);
    audio.Play(audio.hurt, 0.95f, 0.7f);
    SpawnBurst({player.pos.x, player.pos.y - 20}, {230, 62, 62, 255}, 10, 160, 280);
    if (player.hp <= 0) {
        KillPlayer();
    }
}

void Game::KillPlayer()
{
    if (player.dead) return;
    player.hp = 0;
    player.dead = true;
    if (!bossRush) actDeaths++;
    tries = std::max(0, tries - 1);
    player.deathT = tries == 0 ? 2.4f : 1.4f;
    SpawnBoom({player.pos.x, player.pos.y - 20}, 1.0f);
    audio.Play(audio.explosionBig, 0.75f, 0.8f);
    shake = 8;
    if (tries == 0) audio.StopMusic();
}

void Game::AddSlab(float x, float w, float delay)
{
    Hazard h;
    h.kind = HazardKind::Slab;
    h.x = x;
    h.w = w;
    h.delay = delay;
    h.color = {178, 168, 150, 255};
    hazards.push_back(h);
}

void Game::AddFoam(float x, float w, float life)
{
    Hazard h;
    h.kind = HazardKind::Foam;
    h.x = x;
    h.w = w;
    h.life = life;
    h.total = life;
    hazards.push_back(h);
}

void Game::AddFire(float x, float w, float life)
{
    Hazard h;
    h.kind = HazardKind::Fire;
    h.x = x;
    h.w = w;
    h.life = life;
    h.total = life;
    hazards.push_back(h);
}

void Game::BuildProps()
{
    props.clear();
    pickups.clear();
    int count = (int)level.bossTriggers.size();
    for (int i = 0; i < count; i++) {
        float ax = level.bossTriggers[i].x - 8.0f;
        float xs[4] = {ax + 78.0f, ax + 122.0f, ax + 398.0f, ax + 432.0f};
        for (int k = 0; k < 4; k++) {
            float x = xs[k];
            if (x < 16.0f || x > level.w * TILE - 16.0f) continue;
            if (level.SolidAt(x, 210.0f) || !level.SolidAt(x, 226.0f)) continue;
            Prop p;
            p.kind = (k == 1 || k == 3) ? PropKind::Crate : PropKind::Barrel;
            p.pos = {x, 224.0f};
            p.hp = p.kind == PropKind::Barrel ? 14.0f : 18.0f;
            props.push_back(p);
        }
    }
    for (const auto& cp : level.checkpoints) {
        float x = cp.x + 40.0f;
        if (x > level.w * TILE - 16.0f) continue;
        if (level.SolidAt(x, 210.0f) || !level.SolidAt(x, 226.0f)) continue;
        bool nearOther = false;
        for (const auto& p : props)
            if (fabsf(p.pos.x - x) < 24.0f) nearOther = true;
        if (nearOther) continue;
        Prop p;
        p.kind = ((int)props.size() % 3 == 0) ? PropKind::Crate : PropKind::Barrel;
        p.pos = {x, 224.0f};
        p.hp = p.kind == PropKind::Barrel ? 14.0f : 18.0f;
        props.push_back(p);
    }
}

void Game::SpawnPickup(Vector2 pos, bool health)
{
    Pickup p;
    p.kind = health ? PickupKind::Health : PickupKind::Score;
    p.pos = pos;
    p.bob = 0;
    pickups.push_back(p);
}

void Game::DamageProp(int index, int dmg)
{
    if (index < 0 || index >= (int)props.size()) return;
    Prop& p = props[index];
    if (!p.alive) return;
    p.hp -= dmg;
    p.flash = 0.1f;
    if (p.hp > 0) return;
    p.alive = false;
    if (p.kind == PropKind::Crate) {
        SpawnBoom({p.pos.x, p.pos.y - 10}, 0.6f);
        SpawnBurst({p.pos.x, p.pos.y - 10}, {196, 160, 100, 255}, 10, 110, 220);
        audio.Play(audio.explosion, 1.25f, 0.35f);
        bool health = (GetRandomValue(0, 99) < 25);
        SpawnPickup({p.pos.x, p.pos.y - 14}, health);
        return;
    }
    // Explosive barrel: hurts enemies, boss, nearby barrels and careless players.
    SpawnBoom({p.pos.x, p.pos.y - 10}, 1.0f);
    SpawnBurst({p.pos.x, p.pos.y - 10}, {255, 160, 70, 255}, 22, 170, 240);
    audio.Play(audio.explosionBig, 1.15f, 0.5f);
    if (settings.shake) shake = std::max(shake, 5.0f);
    if (!player.dead && fabsf(player.pos.x - p.pos.x) < 42.0f && fabsf(player.pos.y - p.pos.y) < 50.0f)
        DamagePlayer(1);
    for (auto& e : enemies) {
        if (!e.alive) continue;
        if (fabsf(e.pos.x - p.pos.x) < 46.0f && fabsf(e.pos.y - p.pos.y) < 50.0f) {
            e.hp -= 50;
            e.flash = 0.1f;
            if (e.hp <= 0) {
                e.alive = false;
                if (e.id >= 0 && e.id < (int)enemyDead.size()) enemyDead[e.id] = 1;
                SpawnBoom({e.pos.x, e.pos.y - 16}, 0.75f);
                score += 100;
            }
        }
    }
    if (boss.active && !boss.dying && fabsf(boss.pos.x - p.pos.x) < 60.0f) {
        boss.hp -= 30;
        boss.flash = 0.1f;
        if (boss.hp <= 0) {
            boss.hp = 0;
            boss.dying = true;
            boss.state = BossState::Dying;
            boss.deathT = 3.2f;
            if (boss.id == BossId::RoughDraft) boss.Say("SORRY.", 3.0f);
            audio.Play(audio.explosionBig, 0.8f, 1.0f);
            shake = 10;
        }
    }
    for (int j = 0; j < (int)props.size(); j++) {
        if (j == index || !props[j].alive) continue;
        if (fabsf(props[j].pos.x - p.pos.x) < 44.0f)
            DamageProp(j, 99);
    }
}

void Game::GiveSalvage()
{
    if (!player.unlocked[1]) {
        player.unlocked[1] = true;
        player.weapon = 1;
        ShowNotice("SALVAGE: SCATTERGUN", 2.2f);
        audio.Play(audio.clearSfx, 1.2f, 0.5f);
    } else if (!player.unlocked[2]) {
        player.unlocked[2] = true;
        player.weapon = 2;
        ShowNotice("SALVAGE: RAIL DRIVER", 2.2f);
        audio.Play(audio.clearSfx, 1.35f, 0.5f);
    } else {
        ShowNotice("SALVAGE SECURED", 1.5f);
    }
}

void Game::UpdateHazards(float dt)
{
    for (size_t i = 0; i < hazards.size();) {
        Hazard& h = hazards[i];
        if (h.kind == HazardKind::Slab) {
            if (!h.active) {
                h.delay -= dt;
                if (h.delay <= 0) {
                    h.active = true;
                    h.life = 0.55f;
                    h.total = 0.55f;
                    if (!player.dead && player.invuln <= 0 &&
                        player.pos.x >= h.x - h.w * 0.5f && player.pos.x <= h.x + h.w * 0.5f &&
                        player.pos.y > 180.0f) {
                        DamagePlayer(1);
                    }
                    SpawnBoom({h.x, 218}, 0.8f);
                    SpawnBurst({h.x, 220}, h.color, 12, 150, 260);
                    shake = std::fmax(shake, 5.0f);
                    audio.Play(audio.stomp, 0.9f, 0.55f);
                }
            } else {
                h.life -= dt;
                if (h.life <= 0) {
                    hazards.erase(hazards.begin() + i);
                    continue;
                }
            }
            i++;
        } else {
            h.life -= dt;
            if (h.life <= 0) {
                hazards.erase(hazards.begin() + i);
                continue;
            }
            if (h.kind == HazardKind::Foam) {
                if (!player.dead && player.onGround &&
                    fabsf(player.pos.x - h.x) < h.w * 0.5f && player.pos.y >= 214.0f) {
                    player.slow = 0.15f;
                }
            } else if (h.kind == HazardKind::Fire) {
                if (!player.dead && player.invuln <= 0 &&
                    fabsf(player.pos.x - h.x) < h.w * 0.5f && player.pos.y >= 208.0f) {
                    DamagePlayer(1);
                }
            }
            i++;
        }
    }
}

void Game::UpdatePlay(float dt, Input& in)
{
    if (in.pausePressed) {
        scene = Scene::Pause;
        menuIndex = 0;
        audio.Play(audio.uiSelect, 0.9f, 0.6f);
        return;
    }

    if (bossRush) {
        if (bossRushComplete) return;
        bossRushTime += dt;
        if (rushPending) {
            rushDelay -= dt;
            if (rushDelay <= 0) {
                rushPending = false;
                BeginBossRushFight(bossRushIndex);
            }
            return;
        }
    } else {
        actTime += dt;
    }
    if (noticeT > 0) noticeT -= dt;

    for (auto& s : shotHistory) s.age += dt;
    while (!shotHistory.empty() && shotHistory.front().age > 10.0f)
        shotHistory.erase(shotHistory.begin());
    if (shotHistory.size() > 48)
        shotHistory.erase(shotHistory.begin(), shotHistory.begin() + (shotHistory.size() - 48));

    player.Update(dt, *this);
    if (scene != Scene::Play) return;

    if (!bossRush) {
        while (nextCheckpoint < level.checkpoints.size() &&
               player.pos.x >= level.checkpoints[nextCheckpoint].x - 4) {
            checkpoint = level.checkpoints[nextCheckpoint];
            size_t cpIndex = nextCheckpoint;
            nextCheckpoint++;
            enemyDeadCommitted = enemyDead;
            bossesBeatenCommitted = bossesBeaten;
            audio.Play(audio.checkpoint, 1.1f, 0.6f);
            SpawnBurst({checkpoint.x, checkpoint.y - 24}, {242, 193, 78, 255}, 14, 130, 220);
            std::vector<DialogueLine> lines = CheckpointLines(actIndex, (int)cpIndex);
            if (!lines.empty()) {
                StartDialogue(lines, Scene::Play);
                return;
            }
        }
        if (player.onGround && player.invuln <= 0 &&
            (level.HazardAt(player.pos.x - 5.0f, player.pos.y + 2.0f) ||
             level.HazardAt(player.pos.x + 5.0f, player.pos.y + 2.0f))) {
            DamagePlayer(1);
        }
    }

    if (!bossRush && !bossFight && !boss.active && !boss.dying && bossesBeaten < BOSSES_PER_ACT &&
        bossesBeaten < (int)level.bossTriggers.size()) {
        Vector2 trig = level.bossTriggers[bossesBeaten];
        if (player.pos.x >= trig.x - 4.0f) {
            int idx = (actIndex - 1) * BOSSES_PER_ACT + bossesBeaten;
            std::vector<DialogueLine> lines = BossIntroLines(actIndex, bossesBeaten);
            if (!lines.empty()) {
                pendingBossIndex = idx;
                StartDialogue(lines, Scene::Play);
                if (scene == Scene::Dialogue) return;
            } else {
                StartBossFight(idx);
            }
        }
    }

    for (auto& e : enemies) {
        if (!e.active && fabsf(e.pos.x - player.pos.x) < 340.0f &&
            fabsf(e.pos.y - player.pos.y) < 140.0f) {
            e.active = true;
            SpawnBurst({e.pos.x, e.pos.y - 14}, {180, 170, 150, 255}, 5, 80, 120);
        }
    }
    for (auto& e : enemies) e.Update(dt, *this);

    int actBefore = actIndex;
    if (boss.active) {
        boss.Update(dt, *this);
        if (scene != Scene::Play || actIndex != actBefore) return;
    }

    UpdateHazards(dt);
    if (scene != Scene::Play) return;

    for (auto& p : props) if (p.flash > 0) p.flash -= dt;
    for (size_t i = 0; i < pickups.size();) {
        Pickup& p = pickups[i];
        p.bob += dt;
        Rectangle pr = {p.pos.x - 9, p.pos.y - 9 + sinf(p.bob * 4.0f) * 2.0f, 18, 18};
        if (!player.dead && CheckCollisionRecs(pr, player.Hitbox())) {
            if (p.kind == PickupKind::Health) {
                player.hp = std::min(player.maxHp, player.hp + 2);
                ShowNotice("+2 HEALTH", 1.2f);
            } else {
                score += 250;
                ShowNotice("+250", 1.0f);
            }
            audio.Play(audio.checkpoint, 1.3f, 0.45f);
            pickups.erase(pickups.begin() + i);
        } else {
            i++;
        }
    }

    if (boss.active && !boss.dying) {
        Rectangle bb = boss.Hitbox();
        if (CheckCollisionRecs(bb, player.Hitbox())) {
            if (player.pos.x < boss.pos.x) player.pos.x = bb.x - 7.01f;
            else player.pos.x = bb.x + bb.width + 7.01f;
            player.pos.x = std::clamp(player.pos.x, arenaStart + 8.0f,
                                      arenaStart + VW - 16.0f);
            player.vel.x = 0;
            if (player.invuln <= 0) DamagePlayer(1);
        }
    }

    for (size_t i = 0; i < bullets.size();) {
        Bullet& b = bullets[i];
        b.life -= dt;
        if (b.gravity != 0) b.vel.y += b.gravity * dt;
        b.pos.x += b.vel.x * dt;
        b.pos.y += b.vel.y * dt;

        bool dead = b.life <= 0;
        Rectangle br = {b.pos.x - 4, b.pos.y - 3, 8, 6};

        if (!dead && b.kind == BulletKind::Missile) {
            if (b.pos.y >= 224) {
                SpawnBoom({b.pos.x, 221}, 0.9f);
                audio.Play(audio.explosion, 0.85f, 0.6f);
                if (fabsf(player.pos.x - b.pos.x) < 42 && player.pos.y > 195)
                    DamagePlayer(1);
                dead = true;
            }
        } else if (!dead && b.kind != BulletKind::Shockwave) {
            if (level.SolidAt(b.pos.x, b.pos.y)) {
                SpawnBurst(b.pos, {255, 224, 150, 255}, 3, 70, 0);
                dead = true;
            }
        }

        if (!dead && b.kind == BulletKind::Shockwave) {
            Rectangle sr = {b.pos.x - 22, b.pos.y - 18, 44, 18};
            if (!player.dead && player.invuln <= 0 && CheckCollisionRecs(sr, player.Hitbox())) {
                DamagePlayer(b.damage);
                dead = true;
            }
            if (b.pos.x < camX - 80 || b.pos.x > camX + VW + 80) dead = true;
        } else if (!dead && b.fromPlayer) {
            for (int pi = 0; pi < (int)props.size() && !dead; pi++) {
                if (!props[pi].alive) continue;
                Rectangle pr;
                if (props[pi].kind == PropKind::Barrel)
                    pr = {props[pi].pos.x - 7, props[pi].pos.y - 20, 14, 20};
                else
                    pr = {props[pi].pos.x - 8, props[pi].pos.y - 16, 16, 16};
                if (CheckCollisionRecs(br, pr)) {
                    SpawnBurst(b.pos, {255, 224, 150, 255}, 4, 100, 0);
                    DamageProp(pi, b.damage);
                    dead = true;
                }
            }
            for (auto& e : enemies) {
                if (dead) break;
                if (!e.alive || !e.active) continue;
                if (b.lastEnemyId == e.id) continue;
                if (CheckCollisionRecs(br, e.Hitbox())) {
                    b.lastEnemyId = e.id;
                    e.hp -= b.damage;
                    e.flash = 0.09f;
                    SpawnBurst(b.pos, {255, 224, 150, 255}, 5, 110, 0);
                    audio.Play(audio.hit, 1.25f, 0.35f);
                    if (e.hp <= 0) {
                        e.alive = false;
                        if (e.id >= 0 && e.id < (int)enemyDead.size()) enemyDead[e.id] = 1;
                        SpawnBoom({e.pos.x, e.pos.y - 16}, 0.75f);
                        audio.Play(audio.explosion, 0.9f + GetRandomValue(0, 20) / 100.0f, 0.55f);
                        SpawnBurst({e.pos.x, e.pos.y - 16}, {255, 170, 80, 255}, 14, 150, 260);
                        score += 100;
                    }
                    if (b.pierce > 0) b.pierce--; else dead = true;
                    break;
                }
            }
            if (!dead && boss.active && !boss.dying && !b.hitBoss && CheckCollisionRecs(br, boss.Hitbox())) {
                b.hitBoss = true;
                int dmg = b.damage;
                bool coreHit = CheckCollisionRecs(br, boss.Core());
                if (coreHit) dmg = (int)(dmg * 1.6f);
                if (boss.shieldT > 0) dmg = std::max(1, (int)(dmg * 0.4f));
                if (boss.staggerT > 0) dmg = std::max(1, (int)(dmg * 1.35f));
                if (boss.id == BossId::EchoHound) {
                    if (boss.recorded.size() < 16) {
                        if (boss.recorded.empty()) boss.replayTimer = 1.0f;
                        boss.recorded.push_back(b.vel);
                    }
                }
                boss.hp -= dmg;
                boss.flash = 0.09f;
                SpawnBurst(b.pos, {255, 224, 130, 255}, 6, 130, 0);
                audio.Play(audio.hit, 1.1f, 0.45f);
                if (coreHit && boss.staggerT <= 0) {
                    boss.stagger += 14.0f + dmg * 0.35f;
                    if (boss.stagger >= 100.0f) {
                        boss.stagger = 0;
                        boss.staggerT = 2.0f;
                        boss.Say("STAGGERED!", 1.6f);
                        audio.Play(audio.stomp, 0.7f, 0.75f);
                        SpawnBurst({boss.pos.x, boss.pos.y - 50}, {150, 235, 250, 255}, 18, 170, 120);
                    }
                }
                if (b.pierce > 0) b.pierce--; else dead = true;
                if (boss.hp <= 0) {
                    boss.hp = 0;
                    boss.dying = true;
                    boss.state = BossState::Dying;
                    boss.deathT = 3.2f;
                    if (boss.id == BossId::RoughDraft) boss.Say("SORRY.", 3.0f);
                    audio.Play(audio.explosionBig, 0.8f, 1.0f);
                    shake = 10;
                    score += 1000;
                }
            }
        } else if (!dead && !b.fromPlayer) {
            if (!player.dead && player.invuln <= 0 &&
                CheckCollisionRecs(br, player.Hitbox())) {
                DamagePlayer(b.damage);
                dead = true;
            }
        }

        if (dead) bullets.erase(bullets.begin() + i);
        else i++;
    }

    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
                                 [](const Enemy& e) { return !e.alive; }),
                  enemies.end());

    for (size_t i = 0; i < particles.size();) {
        Particle& p = particles[i];
        p.life -= dt;
        p.pos.x += p.vel.x * dt;
        p.pos.y += p.vel.y * dt;
        p.vel.y += p.gravity * dt;
        if (p.life <= 0) particles.erase(particles.begin() + i);
        else i++;
    }
    for (size_t i = 0; i < booms.size();) {
        booms[i].t += dt;
        if (booms[i].t >= booms[i].duration) booms.erase(booms.begin() + i);
        else i++;
    }

    shake = std::fmax(0.0f, shake - 30.0f * dt);

    float target = bossFight ? arenaStart
                             : Clampf(player.pos.x - VW * 0.4f, 0, level.w * TILE - VW);
    camX += (target - camX) * std::fmin(1.0f, 7.0f * dt);
}

void Game::OnBossDefeated()
{
    int slot = bossesBeaten;
    boss.active = false;
    boss.dying = false;
    boss.dead = true;
    boss.state = BossState::Idle;
    boss.callout.clear();
    boss.calloutT = 0;
    bossFight = false;
    hazards.clear();
    shotHistory.clear();
    bullets.clear();
    pickups.clear();
    bossesBeaten = std::min(BOSSES_PER_ACT, bossesBeaten + 1);
    bossesBeatenCommitted = bossesBeaten;
    player.hp = std::min(player.maxHp, player.hp + 2);
    audio.Play(audio.clearSfx, 1.0f, 0.6f);
    SpawnBurst({player.pos.x, player.pos.y - 20}, {242, 193, 78, 255}, 24, 150, 120);
    shake = 6;

    if (bossRush) {
        bossRushIndex++;
        if (slot == 0 || slot == 1 || slot == 2) GiveSalvage();
        if (bossRushIndex >= BOSS_COUNT) {
            bossRushComplete = true;
            victory = true;
            scene = Scene::Clear;
            clearTimer = 0;
            audio.StopMusic();
            audio.PlayJingle(audio.victory, 0.9f);
            return;
        }
        rushPending = true;
        rushDelay = 1.1f;
        ShowNotice((std::string("NEXT: ") + GetBossDef((BossId)bossRushIndex).name).c_str(), 1.8f);
        return;
    }

    if (slot >= 0 && slot < (int)level.bossTriggers.size()) {
        checkpoint = {level.bossTriggers[slot].x - 8.0f + VW - 24.0f, level.bossTriggers[slot].y};
        checkpoint.x = std::min(checkpoint.x, level.w * TILE - 16.0f);
    }

    if (slot >= BOSSES_PER_ACT - 1) {
        if (actIndex >= ACT_COUNT) {
            victory = true;
            StartDialogue(VictoryLines(), Scene::Clear);
        } else {
            pendingAct = actIndex + 1;
            StartDialogue(ActOutroLines(actIndex), Scene::Results);
        }
    } else {
        GiveSalvage();
        std::vector<DialogueLine> lines = BossOutroLines(actIndex, slot);
        if (!lines.empty()) StartDialogue(lines, Scene::Play);
    }
}

bool Game::OnBossPhase(int phase)
{
    std::vector<DialogueLine> lines = BossPhaseLines(actIndex, bossesBeaten, phase);
    if (lines.empty()) return false;
    StartDialogue(lines, Scene::Play);
    return scene == Scene::Dialogue;
}

void Game::LoseGame()
{
    victory = false;
    scene = Scene::Clear;
    clearTimer = 0;
    bossFight = false;
    shake = 0;
    audio.StopMusic();
    audio.PlayJingle(audio.lose, 0.9f);
}

void Game::UpdatePause(float, Input& in)
{
    if (in.cancelPressed || in.pausePressed) {
        scene = Scene::Play;
        audio.Play(audio.uiSelect, 0.9f, 0.6f);
        return;
    }
    if (in.upPressed) {
        menuIndex = (menuIndex + 3) % 4;
        audio.Play(audio.uiMove, 1.0f, 0.6f);
    }
    if (in.downPressed) {
        menuIndex = (menuIndex + 1) % 4;
        audio.Play(audio.uiMove, 1.0f, 0.6f);
    }
    if (in.confirmPressed) {
        audio.Play(audio.uiSelect, 1.0f, 0.7f);
        if (menuIndex == 0) {
            scene = Scene::Play;
        } else if (menuIndex == 1) {
            settingsReturn = Scene::Pause;
            settingsIndex = 0;
            scene = Scene::Settings;
        } else if (menuIndex == 2) {
            controlsReturn = Scene::Pause;
            scene = Scene::Controls;
        } else {
            scene = Scene::Menu;
            bossRush = false;
            bossRushComplete = false;
            menuIndex = 0;
            timer = 0;
            audio.StartMusic(BgmMenu);
        }
    }
}

void Game::UpdateResults(float dt, Input& in)
{
    clearTimer += dt;
    if (clearTimer < 0.6f) return;
    bool any = in.confirmPressed || in.cancelPressed || in.pausePressed || in.jumpPressed || in.shootPressed;
    if (!any) return;
    int next = resultsNextAct;
    if (next > 0) BeginAct(next);
    else {
        scene = Scene::Menu;
        menuIndex = 0;
        timer = 0;
        audio.StartMusic(BgmMenu);
    }
}

void Game::UpdateClear(float dt)
{
    clearTimer += dt;
    float gate = victory ? (bossRush ? 1.2f : 3.0f) : 1.2f;
    if (clearTimer <= gate) return;

    bool any = input.confirmPressed || input.cancelPressed || input.pausePressed ||
               input.jumpPressed || input.shootPressed ||
               input.upPressed || input.downPressed ||
               input.leftPressed || input.rightPressed || GetKeyPressed() != 0;
    if (!any) return;

    particles.clear();
    booms.clear();
    if (victory) {
        if (skipStory || bossRush) {
            scene = Scene::Menu;
            bossRush = false;
            bossRushComplete = false;
            menuIndex = 0;
            timer = 0;
            audio.StartMusic(BgmMenu);
        } else {
            audio.StartMusic(BgmAct7);
            StartDialogue(EpilogueLines(), Scene::Menu);
        }
    } else {
        scene = Scene::Menu;
        bossRush = false;
        bossRushComplete = false;
        menuIndex = 0;
        timer = 0;
        audio.StartMusic(BgmMenu);
    }
}

void Game::Draw()
{
    switch (scene) {
        case Scene::Menu: DrawMenu(); break;
        case Scene::Settings: DrawSettings(); break;
        case Scene::Controls: DrawControls(); break;
        case Scene::ActCard: DrawActCard(); break;
        case Scene::Dialogue: DrawDialogue(); break;
        case Scene::Play: DrawPlay(); break;
        case Scene::Pause: DrawPause(); break;
        case Scene::Clear: DrawClear(); break;
        case Scene::Results: DrawResults(); break;
    }
    if (fade > 0) DrawRectangle(0, 0, (int)VW, (int)VH, {0, 0, 0, (unsigned char)(fade * 255)});
}

void Game::DrawMenu()
{
    float scroll = timer * 10.0f;
    level.DrawBackground(art, scroll);
    DrawRectangle(0, 244, (int)VW, 26, {10, 9, 18, 210});
    Sprite(art.playerIdle, 409, 202, false, WHITE);

    if (art.logo.id) DrawTexture(art.logo, (int)((VW - art.logo.width) / 2), 24, WHITE);

    const char* items[5] = {"START", "BOSS RUSH", "SETTINGS", "CONTROLS", "QUIT"};
    for (int i = 0; i < 5; i++) {
        int y = 112 + i * 22;
        int w = TextW(items[i], 2);
        float x = (VW - w) / 2;
        Text(art, items[i], x, (float)y, 2, i == menuIndex ? ACCENT : Color{224, 224, 236, 255});
    }
    int cy = 112 + menuIndex * 22 + 7 + (int)(sinf(timer * 5.0f) * 1.5f);
    int w = TextW(items[menuIndex], 2);
    DrawTexture(art.cursor, (int)((VW - w) / 2 - 22), cy, ACCENT);
}

void Game::DrawSettings()
{
    if (settingsReturn == Scene::Pause) {
        DrawPlay();
    } else {
        level.DrawBackground(art, timer * 10.0f);
        DrawRectangle(0, 244, (int)VW, 26, {10, 9, 18, 210});
    }
    DrawRectangle(0, 0, (int)VW, (int)VH, {0, 0, 0, 140});

    Panel(64, 26, 352, 216);
    Text(art, "SETTINGS", (VW - TextW("SETTINGS", 2)) / 2, 40, 2, ACCENT);

    const char* labels[7] = {"FULLSCREEN", "SCALE", "SCREEN SHAKE", "MASTER", "MUSIC", "SFX", "BACK"};
    for (int i = 0; i < 7; i++) {
        int y = 76 + i * 22;
        if (i == settingsIndex) {
            DrawRectangle(72, y - 4, 336, 16, {242, 193, 78, 26});
            DrawTexture(art.cursor, 76, y + 1, ACCENT);
        }
        Text(art, labels[i], 92, (float)y, 1, i == settingsIndex ? ACCENT : Color{222, 222, 232, 255});

        char value[16] = "";
        if (i == 0) snprintf(value, sizeof(value), "%s", settings.fullscreen ? "ON" : "OFF");
        else if (i == 1) {
            if (settings.scale == 0) snprintf(value, sizeof(value), "AUTO");
            else snprintf(value, sizeof(value), "%dX", settings.scale);
        } else if (i == 2) snprintf(value, sizeof(value), "%s", settings.shake ? "ON" : "OFF");
        if (i <= 2) Text(art, value, 320, (float)y, 1, {240, 240, 246, 255});

        if (i >= 3 && i <= 5) {
            int val = i == 3 ? settings.master : (i == 4 ? settings.music : settings.sfx);
            for (int b = 0; b < 10; b++) {
                Color c = b < val ? ACCENT : Color{44, 40, 56, 255};
                DrawRectangle(276 + b * 12, y, 9, 7, c);
            }
        }
    }
}

void Game::DrawControls()
{
    if (controlsReturn == Scene::Pause) {
        DrawPlay();
    } else {
        level.DrawBackground(art, timer * 10.0f);
        DrawRectangle(0, 244, (int)VW, 26, {10, 9, 18, 210});
    }
    DrawRectangle(0, 0, (int)VW, (int)VH, {0, 0, 0, 150});

    Panel(48, 24, 384, 224);
    Text(art, "CONTROLS", (VW - TextW("CONTROLS", 2)) / 2, 38, 2, ACCENT);
    DrawRectangle(96, 60, 288, 1, {90, 78, 110, 255});

    const char* labels[10] = {"MOVE", "JUMP", "SHOOT", "AIM UP", "DASH", "WEAPON",
                              "PAUSE", "DIALOGUE", "GAMEPAD", "BACK"};
    const char* values[10] = {"A D  OR ARROW KEYS", "SPACE OR Z", "J X K",
                              "W OR UP", "SHIFT OR R1", "Q OR L1",
                              "ESC OR P", "ENTER OR J X",
                              "STICK A X R1 L1 START", "ESC OR B"};
    for (int i = 0; i < 10; i++) {
        int y = 66 + i * 18;
        Text(art, labels[i], 80, (float)y, 1, ACCENT);
        Text(art, values[i], 196, (float)y, 1, {230, 230, 240, 255});
    }
}

void Game::DrawActCard()
{
    DrawRectangle(0, 0, (int)VW, (int)VH, {8, 8, 14, 255});

    char label[24];
    snprintf(label, sizeof(label), "ACT %s", ACT_NUMBERS[actIndex]);
    TextShadow(art, label, (VW - TextW(label, 2)) / 2, 116, 2, ACCENT);

    const char* title = ACT_TITLES[actIndex];
    TextShadow(art, title, (VW - TextW(title, 4)) / 2, 146, 4, {236, 232, 244, 255});
}

void Game::DrawHazards()
{
    for (const Hazard& h : hazards) {
        if (h.kind == HazardKind::Foam) {
            float f = std::clamp(h.life / std::max(0.01f, h.total), 0.0f, 1.0f);
            unsigned char a = (unsigned char)(120 * f + 30);
            DrawEllipse((int)h.x, 222, h.w * 0.5f, 6, {150, 215, 235, a});
            DrawEllipse((int)h.x, 221, h.w * 0.36f, 4, {225, 248, 255, (unsigned char)(a + 30)});
            DrawRectangle((int)(h.x - h.w * 0.42f), 224, (int)(h.w * 0.84f), 2, {210, 240, 250, (unsigned char)(a + 20)});
        } else if (h.kind == HazardKind::Fire) {
            float f = std::clamp(h.life / std::max(0.01f, h.total), 0.0f, 1.0f);
            unsigned char a = (unsigned char)(160 * f + 40);
            DrawRectangle((int)(h.x - h.w * 0.5f), 208, (int)h.w, 16, {210, 54, 36, a});
            DrawRectangle((int)(h.x - h.w * 0.38f), 204, (int)(h.w * 0.76f), 12, {255, 130, 48, a});
            DrawRectangle((int)(h.x - h.w * 0.22f), 210, (int)(h.w * 0.44f), 8, {255, 220, 130, a});
            DrawRectangle((int)(h.x - h.w * 0.5f), 222, (int)h.w, 2, {255, 92, 42, (unsigned char)(a + 20)});
        } else if (h.kind == HazardKind::Slab) {
            if (!h.active) {
                int alpha = 90 + (int)(sinf(timer * 30.0f) * 60);
                DrawRectangle((int)h.x - 1, 34, 2, 190, {255, 88, 72, (unsigned char)std::clamp(alpha, 50, 210)});
                DrawRectangle((int)(h.x - h.w * 0.5f), 218, (int)h.w, 4, {255, 96, 72, 190});
                DrawTriangle({h.x, 28}, {h.x - 5, 36}, {h.x + 5, 36}, {255, 110, 80, 230});
            } else {
                float f = std::clamp(h.life / std::max(0.01f, h.total), 0.0f, 1.0f);
                unsigned char a = (unsigned char)(230 * f + 25);
                DrawRectangle((int)(h.x - h.w * 0.5f), 184, (int)h.w, 40, {h.color.r, h.color.g, h.color.b, a});
                DrawRectangle((int)(h.x - h.w * 0.5f), 184, (int)h.w, 4, {235, 225, 205, a});
                DrawRectangle((int)(h.x - h.w * 0.5f), 220, (int)h.w, 4, {80, 72, 66, a});
            }
        }
    }
}

void Game::DrawWorld()
{
    level.DrawBackground(art, camX);
    DrawRectangle(0, 224, (int)VW, 46, {10, 12, 16, 255});

    float sx = 0, sy = 0;
    if (settings.shake && shake > 0.1f) {
        sx = GetRandomValue(-100, 100) / 100.0f * shake * 0.55f;
        sy = GetRandomValue(-100, 100) / 100.0f * shake * 0.55f;
    }
    Camera2D cam = {{sx, sy}, {camX, 0}, 0, 1};
    BeginMode2D(cam);

    level.DrawTiles(art, camX);
    level.DrawDecor(art, camX);

    if (bossFight) {
        int pulse = 90 + (int)(sinf(timer * 8.0f) * 50);
        Color gate = {242, 193, 78, (unsigned char)std::clamp(pulse, 50, 180)};
        DrawRectangle((int)arenaStart, 0, 2, (int)VH, gate);
        DrawRectangle((int)(arenaStart + VW) - 2, 0, 2, (int)VH, gate);
    }

    for (auto& cp : level.checkpoints) {
        Color tint = cp.x <= checkpoint.x ? Color{255, 250, 190, 255} : WHITE;
        DrawTexture(art.flag, (int)(cp.x - 8), (int)(cp.y - 34), tint);
    }

    if (level.hasExit) {
        float ex = level.exitPos.x, ey = level.exitPos.y;
        int alpha = 110 + (int)(sinf(timer * 4.0f) * 70);
        DrawRectangle((int)ex - 1, (int)ey - 52, 3, 52,
                      {242, 193, 78, (unsigned char)std::clamp(alpha, 40, 190)});
        DrawTriangle({ex - 6, ey - 52}, {ex + 6, ey - 52}, {ex, ey - 64}, ACCENT);
        Text(art, "EXIT", ex - TextW("EXIT", 1) / 2, ey - 78, 1, ACCENT);
    }

    for (const auto& p : props) {
        if (!p.alive) continue;
        Color tint = p.flash > 0 ? Color{255, 190, 150, 255} : WHITE;
        if (p.kind == PropKind::Barrel)
            DrawTexture(art.decoBarrel, (int)(p.pos.x - 6), (int)(p.pos.y - 20), tint);
        else
            DrawTexture(art.tileCrate, (int)(p.pos.x - 8), (int)(p.pos.y - 16), tint);
    }
    for (const auto& p : pickups) {
        if (!p.alive) continue;
        int y = (int)(p.pos.y - 12 + sinf(p.bob * 4.0f) * 2.0f);
        if (p.kind == PickupKind::Health) {
            DrawRectangle((int)p.pos.x - 5, y - 2, 10, 4, {214, 76, 70, 255});
            DrawRectangle((int)p.pos.x - 2, y - 5, 4, 10, {214, 76, 70, 255});
            DrawRectangle((int)p.pos.x - 1, y - 1, 2, 2, {255, 220, 200, 255});
        } else {
            DrawRectangle((int)p.pos.x - 3, y - 3, 6, 6, {242, 193, 78, 255});
            DrawRectangle((int)p.pos.x - 1, y - 1, 2, 2, {255, 244, 180, 255});
        }
    }

    for (auto& e : enemies) e.Draw(art, actIndex);
    if (boss.active || boss.dying) boss.Draw(art);
    player.Draw(art);
    DrawHazards();

    for (auto& b : bullets) {
        if (b.kind == BulletKind::Player) {
            if (b.style == 2) {
                DrawRectangle((int)(b.pos.x - 8), (int)(b.pos.y - 1), 16, 3, {120, 240, 250, 255});
                DrawRectangle((int)(b.pos.x - 5), (int)(b.pos.y), 10, 1, WHITE);
            } else if (b.style == 1) {
                DrawRectangle((int)(b.pos.x - 3), (int)(b.pos.y - 2), 6, 4, {255, 176, 72, 255});
                DrawRectangle((int)(b.pos.x - 1), (int)(b.pos.y - 1), 2, 2, {255, 244, 180, 255});
            } else {
                DrawTexture(art.bullet, (int)(b.pos.x - 4), (int)(b.pos.y - 1), WHITE);
            }
        } else if (b.kind == BulletKind::Enemy) {
            DrawTexture(art.ebullet, (int)(b.pos.x - 3), (int)(b.pos.y - 2), WHITE);
        } else if (b.kind == BulletKind::Missile) {
            Sprite(art.missile, b.pos.x - 8, b.pos.y - 3, b.vel.x > 0, WHITE);
        } else {
            DrawTexture(art.shockwave, (int)(b.pos.x - 24), (int)(b.pos.y - 18), WHITE);
        }
    }

    for (auto& p : particles) {
        Color c = p.color;
        c.a = (unsigned char)std::clamp((int)(255.0f * p.life / p.maxLife), 0, 255);
        DrawRectangle((int)(p.pos.x - p.size / 2), (int)(p.pos.y - p.size / 2),
                      (int)p.size, (int)p.size, c);
    }

    for (auto& b : booms) {
        if (b.flash) {
            float w = 14 * b.scale, h = 12 * b.scale;
            DrawTexturePro(art.flash, {0, 0, 14, 12}, {b.pos.x - w / 2, b.pos.y - h / 2, w, h},
                           {0, 0}, 0, WHITE);
        } else {
            int frame = std::min(4, (int)(b.t / b.duration * 5));
            Texture2D t = art.explosion[frame];
            float w = t.width * b.scale, h = t.height * b.scale;
            DrawTexturePro(t, {0, 0, (float)t.width, (float)t.height},
                           {b.pos.x - w / 2, b.pos.y - h / 2, w, h}, {0, 0}, 0, WHITE);
        }
    }

    EndMode2D();
}

void Game::DrawPlay()
{
    DrawWorld();
    if (player.dead && tries == 0) {
        float t = std::clamp(1.0f - player.deathT / 2.4f, 0.0f, 1.0f);
        DrawRectangle(0, 0, (int)VW, (int)VH, {50, 0, 0, (unsigned char)(t * 110)});
    }
    DrawHud();
}

void Game::DrawPause()
{
    DrawPlay();
    DrawRectangle(0, 0, (int)VW, (int)VH, {0, 0, 0, 150});
    Panel(100, 50, 280, 184);
    Text(art, "PAUSED", (VW - TextW("PAUSED", 3)) / 2, 64, 3, ACCENT);

    const char* items[4] = {"RESUME", "SETTINGS", "CONTROLS", "MAIN MENU"};
    for (int i = 0; i < 4; i++) {
        int y = 112 + i * 24;
        int w = TextW(items[i], 2);
        float x = (VW - w) / 2;
        Text(art, items[i], x, (float)y, 2, i == menuIndex ? ACCENT : Color{224, 224, 236, 255});
    }
    int y = 112 + menuIndex * 24 + 7;
    int w = TextW(items[menuIndex], 2);
    DrawTexture(art.cursor, (int)((VW - w) / 2 - 22), y, ACCENT);
}

void Game::DrawResults()
{
    DrawWorld();
    DrawRectangle(0, 0, (int)VW, (int)VH, {0, 0, 0, 150});
    DrawRectangle(72, 32, 336, 206, {0, 0, 0, 120});
    DrawRectangle(70, 30, 336, 206, {14, 18, 24, 244});
    DrawRectangle(70, 30, 336, 1, {242, 193, 78, 255});
    DrawRectangle(70, 235, 336, 1, {242, 193, 78, 255});
    DrawRectangle(70, 30, 1, 206, {242, 193, 78, 255});
    DrawRectangle(405, 30, 1, 206, {242, 193, 78, 255});

    char head[48];
    snprintf(head, sizeof(head), "ACT %s CLEAR", ACT_NUMBERS[std::clamp(resultsAct, 1, ACT_COUNT)]);
    TextShadow(art, head, (VW - TextW(head, 2)) / 2, 44, 2, ACCENT);
    DrawRectangle(94, 66, 288, 1, {82, 94, 108, 255});

    int mins = (int)(actTime / 60.0f);
    float secs = actTime - mins * 60.0f;
    char line[64];
    snprintf(line, sizeof(line), "TIME       %02d:%04.1f", mins, secs);
    Text(art, line, 102, 80, 1, {240, 234, 220, 255});
    snprintf(line, sizeof(line), "DEATHS     %d", actDeaths);
    Text(art, line, 102, 98, 1, {240, 234, 220, 255});
    snprintf(line, sizeof(line), "SCORE      %d", score);
    Text(art, line, 102, 116, 1, {240, 234, 220, 255});

    // Rank rewards a fast, clean clear with a strong score. Longer acts get a
    // proportionally longer par time and score target.
    int act = std::clamp(resultsAct, 1, ACT_COUNT);
    float par = 180.0f + act * 35.0f;
    float target = 3000.0f + act * 600.0f;
    float timePenalty = std::max(0.0f, actTime - par) / par * 30.0f;
    float scorePenalty = std::max(0.0f, target - score) / target * 15.0f;
    float perf = 100.0f - actDeaths * 18.0f - timePenalty - scorePenalty;
    char rank = 'C';
    if (perf >= 90.0f) rank = 'S';
    else if (perf >= 75.0f) rank = 'A';
    else if (perf >= 55.0f) rank = 'B';
    char rankText[8];
    snprintf(rankText, sizeof(rankText), "RANK %c", rank);
    TextShadow(art, rankText, (VW - TextW(rankText, 3)) / 2, 148, 3, ACCENT);
    DrawRectangle(94, 182, 288, 1, {82, 94, 108, 255});
    if (fmodf(timer, 0.9f) < 0.6f) {
        const char* key = "PRESS ENTER";
        Text(art, key, (VW - TextW(key, 1)) / 2, 200, 1, {240, 234, 220, 255});
    }
}

void Game::DrawClear()
{
    DrawWorld();
    DrawRectangle(0, 0, (int)VW, (int)VH, {0, 0, 0, (unsigned char)(victory ? 100 : 120)});

    if (victory && bossRushComplete) {
        const char* msg = "BOSS RUSH CLEAR";
        TextShadow(art, msg, (VW - TextW(msg, 3)) / 2, 92, 3, ACCENT);
        int mins = (int)(bossRushTime / 60.0f);
        float secs = bossRushTime - mins * 60.0f;
        char buf[48];
        snprintf(buf, sizeof(buf), "TIME %02d:%04.1f", mins, secs);
        TextShadow(art, buf, (VW - TextW(buf, 2)) / 2, 134, 2, {240, 234, 220, 255});
        if (clearTimer > 1.2f && fmodf(clearTimer, 1.0f) < 0.65f) {
            const char* key = "PRESS ANY KEY";
            TextShadow(art, key, (VW - TextW(key, 2)) / 2, 172, 2, {240, 236, 248, 255});
        }
        return;
    }

    if (victory) {
        if (clearTimer < 3.0f) {
            const char* msg = "CONGRATULATIONS!";
            TextShadow(art, msg, (VW - TextW(msg, 4)) / 2, 96, 4, ACCENT);
        } else {
            const char* msg = "GAME OVER";
            TextShadow(art, msg, (VW - TextW(msg, 5)) / 2, 92, 5, ACCENT);
            if (fmodf(clearTimer, 1.0f) < 0.65f) {
                const char* key = "PRESS ANY KEY";
                TextShadow(art, key, (VW - TextW(key, 2)) / 2, 158, 2,
                           {240, 236, 248, 255});
            }
        }
    } else {
        DrawRectangle(0, 0, (int)VW, (int)VH, {80, 0, 0, 26});
        const char* msg = "GAME OVER";
        TextShadow(art, msg, (VW - TextW(msg, 5)) / 2, 100, 5, ACCENT);
        const char* sub = "NO TRIES LEFT";
        TextShadow(art, sub, (VW - TextW(sub, 1)) / 2, 152, 1, {200, 190, 208, 255});
        if (clearTimer > 1.2f && fmodf(clearTimer, 1.0f) < 0.65f) {
            const char* key = "PRESS ANY KEY";
            TextShadow(art, key, (VW - TextW(key, 2)) / 2, 172, 2,
                       {240, 236, 248, 255});
        }
    }
}

static void DrawMeter(int x, int y, int w, int h, float fill, Color color, Color hi, Color lo)
{
    DrawRectangle(x, y, w, h, {104, 118, 132, 255});
    DrawRectangle(x + 1, y + 1, w - 2, h - 2, {22, 20, 24, 255});
    int fw = (int)((w - 2) * std::clamp(fill, 0.0f, 1.0f) + 0.5f);
    if (fw <= 0) return;
    DrawRectangle(x + 1, y + 1, fw, h - 2, color);
    DrawRectangle(x + 1, y + 1, fw, 1, hi);
    DrawRectangle(x + 1, y + h - 2, fw, 1, lo);
}

void Game::DrawHud()
{
    const Color cream = {240, 234, 220, 255};
    const int bx = 40;

    // Top-left status panel: labeled bars and framed pips.
    BevelFrame(8, 6, 136, 64, {10, 14, 20, 240});
    Text(art, "HP", 14, 13, 1, cream);
    const int hpY = 12, hpW = 98, hpH = 9;
    DrawRectangle(bx, hpY, hpW, hpH, {104, 118, 132, 255});
    DrawRectangle(bx + 1, hpY + 1, hpW - 2, hpH - 2, {30, 22, 26, 255});
    int segW = (hpW - 2) / std::max(1, player.maxHp);
    bool lowHp = player.hp > 0 && player.hp <= 2;
    bool pulse = lowHp && fmodf(timer, 0.6f) < 0.3f;
    for (int i = 0; i < player.maxHp; i++) {
        int sx = bx + 1 + i * segW;
        int sw = (i == player.maxHp - 1) ? (hpW - 2 - i * segW) : segW - 1;
        if (i < player.hp) {
            Color fill = lowHp ? (pulse ? Color{248, 132, 68, 255} : Color{202, 52, 44, 255})
                               : Color{200, 50, 44, 255};
            Color hi = lowHp ? Color{255, 220, 156, 255} : Color{248, 126, 92, 255};
            Color lo = lowHp ? Color{140, 62, 30, 255} : Color{126, 26, 26, 255};
            DrawRectangle(sx, hpY + 1, sw, 7, fill);
            DrawRectangle(sx, hpY + 1, sw, 1, hi);
            DrawRectangle(sx, hpY + 7, sw, 1, lo);
        } else {
            DrawRectangle(sx, hpY + 1, sw, 7, {42, 30, 34, 255});
            DrawRectangle(sx, hpY + 7, sw, 1, {24, 18, 22, 255});
        }
    }

    Text(art, "TRY", 14, 25, 1, cream);
    for (int i = 0; i < maxTries; i++) {
        int x = bx + i * 15, y = 25;
        bool on = i < tries;
        DrawRectangle(x, y, 12, 9, on ? Color{154, 122, 58, 255} : Color{80, 92, 104, 255});
        DrawRectangle(x + 1, y + 1, 10, 7, on ? Color{242, 193, 78, 255} : Color{30, 34, 40, 255});
        if (on) {
            DrawRectangle(x + 1, y + 1, 10, 1, {255, 226, 138, 255});
            DrawRectangle(x + 1, y + 7, 10, 1, {170, 128, 48, 255});
        }
    }

    Text(art, "DASH", 14, 36, 1, cream);
    float dashReady = std::clamp(1.0f - player.dashCd / 0.75f, 0.0f, 1.0f);
    bool ready = dashReady >= 1.0f;
    DrawMeter(bx, 36, 98, 8, dashReady,
              ready ? Color{112, 228, 242, 255} : Color{70, 136, 154, 255},
              ready ? Color{190, 248, 252, 255} : Color{112, 180, 196, 255},
              ready ? Color{50, 122, 142, 255} : Color{38, 84, 98, 255});

    DrawRectangle(14, 48, 120, 1, {58, 70, 82, 255});
    static const char* weaponNames[3] = {"PULSE RIFLE", "SCATTERGUN", "RAIL DRIVER"};
    DrawTexture(art.hudAmmo, 14, 52, WHITE);
    Text(art, weaponNames[std::clamp(player.weapon, 0, 2)], 28, 53, 1, cream);

    // Top-right is reserved for the Boss Rush timer only.
    if (bossRush) {
        int mins = (int)(bossRushTime / 60.0f);
        float secs = bossRushTime - mins * 60.0f;
        char tb[32];
        snprintf(tb, sizeof(tb), "%02d:%04.1f", mins, secs);
        int tw = TextW(tb, 1);
        int tx = (int)VW - 12 - tw;
        DrawRectangle(tx - 5, 8, tw + 10, 12, {10, 14, 20, 220});
        DrawRectangle(tx - 5, 8, tw + 10, 1, {98, 112, 126, 255});
        Text(art, tb, (float)tx, 10, 1, cream);
    }

    if (noticeT > 0 && !notice.empty()) {
        int nw = TextW(notice.c_str(), 1);
        int nx = ((int)VW - nw) / 2;
        DrawRectangle(nx - 6, 28, nw + 12, 14, {8, 12, 16, 215});
        DrawRectangleLinesEx({(float)nx - 6, 28, (float)nw + 12, 14}, 1, {242, 193, 78, 180});
        Text(art, notice.c_str(), (float)nx, 32, 1, cream);
    }

    if (boss.active && !boss.dead && boss.calloutT > 0 && !boss.callout.empty()) {
        int cw = TextW(boss.callout.c_str(), 1);
        int cx = ((int)VW - cw) / 2;
        DrawRectangle(cx - 6, 8, cw + 12, 14, {8, 8, 12, 205});
        DrawRectangleLinesEx({(float)cx - 6, 8, (float)cw + 12, 14}, 1, {242, 193, 78, 160});
        Text(art, boss.callout.c_str(), (float)cx, 12, 1, {248, 236, 200, 255});
    }

    if (bossFight && boss.active && !boss.dead && !boss.dying) {
        float ratio = std::clamp(boss.hp / boss.maxHp, 0.0f, 1.0f);
        int x = 120, y = 245, w = 240, h = 9;
        const char* bossName = GetBossDef(boss.id).name;
        int nameW = TextW(bossName, 1);
        int nameX = x + (w - nameW) / 2;
        int plateX = nameX - 6, plateW = nameW + 12, plateY = 229;
        DrawRectangle(plateX, plateY, plateW, 12, {10, 14, 20, 224});
        DrawRectangle(plateX, plateY, plateW, 1, {98, 112, 126, 255});
        DrawRectangle(plateX, plateY + 11, plateW, 1, {44, 54, 64, 255});
        Text(art, bossName, (float)nameX, (float)(plateY + 2), 1, cream);

        DrawRectangle(x - 3, y - 3, w + 6, h + 6, {214, 170, 68, 255});
        DrawRectangle(x - 2, y - 2, w + 4, h + 4, {26, 34, 42, 255});
        DrawRectangle(x - 1, y - 1, w + 2, h + 2, {98, 112, 126, 255});
        DrawRectangle(x, y, w, h, {32, 20, 24, 255});
        int fw = (int)(w * ratio + 0.5f);
        if (fw > 0) {
            DrawRectangle(x, y, fw, h, {200, 50, 44, 255});
            DrawRectangle(x, y, fw, 2, {248, 126, 92, 255});
            DrawRectangle(x, y + h - 2, fw, 2, {126, 26, 26, 255});
        }
        for (int i = 1; i < 10; i++)
            DrawRectangle(x + w * i / 10, y, 1, h, {18, 14, 18, 255});
        if (boss.maxPhase == 2) {
            DrawRectangle(x + w / 2 - 1, y - 1, 2, h + 2, {242, 222, 164, 255});
        } else {
            DrawRectangle(x + w / 3 - 1, y - 1, 2, h + 2, {242, 222, 164, 255});
            DrawRectangle(x + (w * 2) / 3 - 1, y - 1, 2, h + 2, {242, 222, 164, 255});
        }

        float st = boss.staggerT > 0 ? std::clamp(boss.staggerT / 2.0f, 0.0f, 1.0f)
                                     : std::clamp(boss.stagger / 100.0f, 0.0f, 1.0f);
        int sx = 156, sy = 260, sw = 168, sh = 4;
        DrawRectangle(sx, sy, sw, sh, {98, 112, 126, 255});
        DrawRectangle(sx + 1, sy + 1, sw - 2, sh - 2, {22, 20, 24, 255});
        int sfw = (int)((sw - 2) * st + 0.5f);
        if (sfw > 0)
            DrawRectangle(sx + 1, sy + 1, sfw, sh - 2,
                          boss.staggerT > 0 ? Color{150, 235, 250, 255} : Color{242, 193, 78, 255});
    }
}
