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
static const Color INK = {12, 12, 22, 226};

static float Clampf(float v, float lo, float hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

bool Game::Init()
{
    LoadSettings();
    if (!art.Load()) {
        TraceLog(LOG_ERROR, "IRON TIDE: art missing, run tools/pixelart.py");
        return false;
    }
    audio.Load(settings);
    if (!level.Load(Asset("level.txt").c_str())) {
        TraceLog(LOG_ERROR, "IRON TIDE: level.txt missing, run tools/make_level.py");
        return false;
    }
    SetRandomSeed((unsigned)GetTime());
    checkpoint = level.spawn;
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
    scene = Scene::Play;
    bossFight = false;
    checkpoint = level.spawn;
    nextCheckpoint = 0;
    player.Reset(level.spawn);
    BuildEnemies();
    ResetBoss();
    bullets.clear();
    particles.clear();
    booms.clear();
    camX = 0;
    shake = 0;
    fade = 1;
    clearTimer = 0;
}

void Game::BuildEnemies()
{
    enemies.clear();
    for (auto& p : level.grunts) {
        Enemy e;
        e.type = EnemyType::Grunt;
        e.pos = e.origin = p;
        e.hp = 30;
        e.timer = 0.7f + GetRandomValue(0, 60) / 100.0f;
        e.anim = GetRandomValue(0, 100) / 100.0f;
        enemies.push_back(e);
    }
    for (auto& p : level.turrets) {
        Enemy e;
        e.type = EnemyType::Turret;
        e.pos = e.origin = p;
        e.hp = 40;
        e.timer = 1.2f;
        e.anim = GetRandomValue(0, 100) / 100.0f;
        enemies.push_back(e);
    }
    for (auto& p : level.drones) {
        Enemy e;
        e.type = EnemyType::Drone;
        e.pos = e.origin = p;
        e.hp = 20;
        e.timer = 1.4f;
        enemies.push_back(e);
    }
}

void Game::ResetBoss()
{
    boss.active = false;
    boss.dying = false;
    boss.dead = false;
    boss.pos = {2760, 224};
    boss.hp = boss.maxHp;
    boss.phase = 1;
    boss.state = BossState::Idle;
    boss.timer = 1.0f;
    boss.flash = 0;
    boss.deathT = 0;
    boss.shots = boss.fired = boss.cycle = 0;
}

void Game::Respawn()
{
    bullets.clear();
    particles.clear();
    booms.clear();
    BuildEnemies();
    ResetBoss();
    bossFight = false;
    player.Reset(checkpoint);
    player.invuln = 2.0f;
    camX = Clampf(checkpoint.x - VW * 0.4f, 0, level.w * TILE - VW);
    scene = Scene::Play;
    fade = 1;
}

void Game::Update(float dt, Input in)
{
    input = in;
    timer += dt;
    if (fade > 0) fade = std::fmax(0.0f, fade - dt * 3.0f);

    switch (scene) {
        case Scene::Menu: UpdateMenu(dt, in); break;
        case Scene::Settings: UpdateSettings(dt, in); break;
        case Scene::Play: UpdatePlay(dt, in); break;
        case Scene::Pause: UpdatePause(dt, in); break;
        case Scene::Clear: UpdateClear(dt); break;
    }

    if (displayDirty) {
        ApplyDisplay();
        displayDirty = false;
    }
}

void Game::UpdateMenu(float, Input& in)
{
    if (in.upPressed) {
        menuIndex = (menuIndex + 2) % 3;
        audio.Play(audio.uiMove, 1.0f, 0.6f);
    }
    if (in.downPressed) {
        menuIndex = (menuIndex + 1) % 3;
        audio.Play(audio.uiMove, 1.0f, 0.6f);
    }
    if (in.confirmPressed) {
        audio.Play(audio.uiSelect, 1.0f, 0.7f);
        if (menuIndex == 0) StartGame();
        else if (menuIndex == 1) {
            settingsReturn = Scene::Menu;
            settingsIndex = 0;
            scene = Scene::Settings;
        } else {
            quit = true;
        }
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

void Game::SpawnBullet(Vector2 pos, Vector2 vel, int damage, BulletKind kind, bool fromPlayer, float gravity)
{
    Bullet b;
    b.pos = pos;
    b.vel = vel;
    b.damage = damage;
    b.kind = kind;
    b.fromPlayer = fromPlayer;
    b.gravity = gravity;
    b.life = kind == BulletKind::Shockwave ? 2.4f : 3.0f;
    bullets.push_back(b);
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
        player.hp = 0;
        player.dead = true;
        player.deathT = 1.4f;
        SpawnBoom({player.pos.x, player.pos.y - 20}, 1.0f);
        audio.Play(audio.explosionBig, 0.75f, 0.8f);
        shake = 8;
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

    player.Update(dt, *this);

    while (nextCheckpoint < level.checkpoints.size() &&
           player.pos.x >= level.checkpoints[nextCheckpoint].x - 4) {
        checkpoint = level.checkpoints[nextCheckpoint];
        nextCheckpoint++;
        audio.Play(audio.checkpoint, 1.1f, 0.6f);
        SpawnBurst({checkpoint.x, checkpoint.y - 24}, {242, 193, 78, 255}, 14, 130, 220);
    }

    if (!bossFight && player.pos.x >= level.bossTrigger.x) {
        bossFight = true;
        boss.Reset({2760, 224});
        shake = 6;
        audio.Play(audio.stomp, 0.7f, 0.6f);
        SpawnBurst({2760, 160}, {200, 190, 170, 255}, 22, 180, 220);
    }

    for (auto& e : enemies) e.Update(dt, *this);
    if (boss.active) boss.Update(dt, *this);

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
            if (b.pos.x < camX - 80) dead = true;
        } else if (!dead && b.fromPlayer) {
            for (auto& e : enemies) {
                if (!e.alive) continue;
                if (CheckCollisionRecs(br, e.Hitbox())) {
                    e.hp -= b.damage;
                    e.flash = 0.09f;
                    dead = true;
                    SpawnBurst(b.pos, {255, 224, 150, 255}, 5, 110, 0);
                    audio.Play(audio.hit, 1.25f, 0.35f);
                    if (e.hp <= 0) {
                        e.alive = false;
                        SpawnBoom({e.pos.x, e.pos.y - 16}, 0.75f);
                        audio.Play(audio.explosion, 0.9f + GetRandomValue(0, 20) / 100.0f, 0.55f);
                        SpawnBurst({e.pos.x, e.pos.y - 16}, {255, 170, 80, 255}, 14, 150, 260);
                    }
                    break;
                }
            }
            if (!dead && boss.active && !boss.dying && CheckCollisionRecs(br, boss.Hitbox())) {
                int dmg = b.damage;
                if (CheckCollisionRecs(br, boss.Core())) dmg = (int)(dmg * 1.6f);
                boss.hp -= dmg;
                boss.flash = 0.09f;
                dead = true;
                SpawnBurst(b.pos, {255, 224, 130, 255}, 6, 130, 0);
                audio.Play(audio.hit, 1.1f, 0.45f);
                if (boss.hp <= 0) {
                    boss.hp = 0;
                    boss.dying = true;
                    boss.state = BossState::Dying;
                    boss.deathT = 3.2f;
                    audio.Play(audio.explosionBig, 0.8f, 1.0f);
                    shake = 10;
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

    float target = bossFight ? level.bossTrigger.x - 8.0f
                             : Clampf(player.pos.x - VW * 0.4f, 0, level.w * TILE - VW);
    camX += (target - camX) * std::fmin(1.0f, 7.0f * dt);
}

void Game::UpdatePause(float, Input& in)
{
    if (in.cancelPressed || in.pausePressed) {
        scene = Scene::Play;
        audio.Play(audio.uiSelect, 0.9f, 0.6f);
        return;
    }
    if (in.upPressed) {
        menuIndex = (menuIndex + 2) % 3;
        audio.Play(audio.uiMove, 1.0f, 0.6f);
    }
    if (in.downPressed) {
        menuIndex = (menuIndex + 1) % 3;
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
        } else {
            scene = Scene::Menu;
            menuIndex = 0;
            timer = 0;
        }
    }
}

void Game::UpdateClear(float dt)
{
    clearTimer += dt;
    if (GetRandomValue(0, 2) == 0) {
        Particle p;
        p.pos = {(float)GetRandomValue(2400, 2880), (float)GetRandomValue(190, 270)};
        p.vel = {(float)GetRandomValue(-12, 12), (float)-GetRandomValue(18, 55)};
        p.maxLife = p.life = 1.4f;
        p.size = 2;
        p.gravity = 0;
        p.color = {242, 193, 78, 255};
        particles.push_back(p);
    }
    for (size_t i = 0; i < particles.size();) {
        Particle& p = particles[i];
        p.life -= dt;
        p.pos.x += p.vel.x * dt;
        p.pos.y += p.vel.y * dt;
        if (p.life <= 0) particles.erase(particles.begin() + i);
        else i++;
    }
    for (size_t i = 0; i < booms.size();) {
        booms[i].t += dt;
        if (booms[i].t >= booms[i].duration) booms.erase(booms.begin() + i);
        else i++;
    }
    if (clearTimer > 5.5f) {
        scene = Scene::Menu;
        menuIndex = 0;
        timer = 0;
        particles.clear();
        booms.clear();
    }
}

void Game::Draw()
{
    switch (scene) {
        case Scene::Menu: DrawMenu(); break;
        case Scene::Settings: DrawSettings(); break;
        case Scene::Play: DrawPlay(); break;
        case Scene::Pause: DrawPause(); break;
        case Scene::Clear: DrawClear(); break;
    }
    if (fade > 0) DrawRectangle(0, 0, (int)VW, (int)VH, {0, 0, 0, (unsigned char)(fade * 255)});
}

void Game::DrawMenu()
{
    float scroll = timer * 10.0f;
    level.DrawBackground(art, scroll);
    DrawRectangle(0, 244, (int)VW, 26, {10, 9, 18, 210});
    Sprite(art.playerIdle, 412, 206, false, WHITE);

    if (art.logo.id) DrawTexture(art.logo, (int)((VW - art.logo.width) / 2), 24, WHITE);

    const char* items[3] = {"START", "SETTINGS", "QUIT"};
    for (int i = 0; i < 3; i++) {
        int y = 142 + i * 26;
        int w = TextW(items[i], 2);
        float x = (VW - w) / 2;
        Text(art, items[i], x, (float)y, 2, i == menuIndex ? ACCENT : Color{224, 224, 236, 255});
    }
    int cy = 142 + menuIndex * 26 + 7 + (int)(sinf(timer * 5.0f) * 1.5f);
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

void Game::DrawPlay()
{
    level.DrawBackground(art, camX);
    DrawRectangle(0, 220, (int)VW, 50, {10, 12, 16, 255});

    float sx = 0, sy = 0;
    if (settings.shake && shake > 0.1f) {
        sx = GetRandomValue(-100, 100) / 100.0f * shake * 0.55f;
        sy = GetRandomValue(-100, 100) / 100.0f * shake * 0.55f;
    }
    Camera2D cam = {{sx, sy}, {camX, 0}, 0, 1};
    BeginMode2D(cam);

    level.DrawTiles(art, camX);
    level.DrawDecor(art, camX);

    for (auto& cp : level.checkpoints) {
        Color tint = cp.x <= checkpoint.x ? Color{255, 250, 190, 255} : WHITE;
        DrawTexture(art.flag, (int)(cp.x - 8), (int)(cp.y - 34), tint);
    }

    for (auto& e : enemies) e.Draw(art);
    if (boss.active || boss.dying) boss.Draw(art);
    player.Draw(art);

    for (auto& b : bullets) {
        if (b.kind == BulletKind::Player) {
            DrawTexture(art.bullet, (int)(b.pos.x - 4), (int)(b.pos.y - 1), WHITE);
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
    DrawHud();
}

void Game::DrawPause()
{
    DrawPlay();
    DrawRectangle(0, 0, (int)VW, (int)VH, {0, 0, 0, 150});
    Panel(110, 60, 260, 158);
    Text(art, "PAUSED", (VW - TextW("PAUSED", 3)) / 2, 74, 3, ACCENT);

    const char* items[3] = {"RESUME", "SETTINGS", "MAIN MENU"};
    for (int i = 0; i < 3; i++) {
        int y = 122 + i * 24;
        int w = TextW(items[i], 2);
        float x = (VW - w) / 2;
        Text(art, items[i], x, (float)y, 2, i == menuIndex ? ACCENT : Color{224, 224, 236, 255});
    }
    int y = 122 + menuIndex * 24 + 7;
    int w = TextW(items[menuIndex], 2);
    DrawTexture(art.cursor, (int)((VW - w) / 2 - 22), y, ACCENT);
}

void Game::DrawClear()
{
    float bx = 2400.0f;
    level.DrawBackground(art, bx);
    Camera2D cam = {{0, 0}, {bx, 0}, 0, 1};
    BeginMode2D(cam);
    level.DrawTiles(art, bx);
    level.DrawDecor(art, bx);
    Sprite(art.playerIdle, 2598, 124, false, WHITE, 2);
    for (auto& p : particles) {
        Color c = p.color;
        c.a = (unsigned char)std::clamp((int)(255.0f * p.life / p.maxLife), 0, 255);
        DrawRectangle((int)p.pos.x, (int)p.pos.y, (int)p.size, (int)p.size, c);
    }
    EndMode2D();

    if (art.logo.id) DrawTexture(art.logo, (int)((VW - art.logo.width) / 2), 8, WHITE);
    DrawTextureEx(art.hudHp, {VW / 2 - 24, 70}, 0, 4, WHITE);
}

void Game::DrawHud()
{
    for (int i = 0; i < player.maxHp; i++) {
        Color c = i < player.hp ? WHITE : Color{58, 50, 64, 255};
        DrawTexture(art.hudHp, 10 + i * 14, 8, c);
    }

    if (bossFight && boss.active && !boss.dead && !boss.dying) {
        float ratio = std::clamp(boss.hp / boss.maxHp, 0.0f, 1.0f);
        int x = 120, y = 250, w = 240, h = 9;
        DrawRectangle(x - 2, y - 2, w + 4, h + 4, {8, 8, 12, 220});
        DrawRectangleLinesEx({(float)x - 2, (float)y - 2, (float)w + 4, (float)h + 4}, 1, ACCENT);
        DrawRectangle(x, y, (int)(w * ratio), h, {206, 52, 46, 255});
        DrawRectangle(x, y, (int)(w * ratio), 2, {248, 128, 86, 255});
        for (int i = 1; i < 10; i++)
            DrawRectangle(x + w * i / 10, y, 1, h, {16, 14, 22, 255});
    }
}
