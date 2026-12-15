#include "game.hpp"
#include "paths.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <direct.h>
#include <string>

static bool Pad()
{
    return IsGamepadAvailable(0);
}

static Input ReadInput()
{
    Input in;
    bool pad = Pad();

    in.left = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT) ||
              (pad && (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_LEFT) ||
                       GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X) < -0.35f));
    in.right = IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT) ||
               (pad && (IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_RIGHT) ||
                        GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X) > 0.35f));
    in.up = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP) ||
            (pad && IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_UP));
    in.down = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN) ||
              (pad && IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_DOWN));

    in.leftPressed = IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT) ||
                     (pad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_LEFT));
    in.rightPressed = IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT) ||
                      (pad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_RIGHT));
    in.upPressed = IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP) ||
                   (pad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_UP));
    in.downPressed = IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN) ||
                     (pad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_DOWN));

    in.jump = IsKeyDown(KEY_SPACE) || IsKeyDown(KEY_Z) ||
              (pad && IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN));
    in.jumpPressed = IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_Z) ||
                     (pad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN));
    in.shoot = IsKeyDown(KEY_J) || IsKeyDown(KEY_X) || IsKeyDown(KEY_K) ||
               (pad && IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_LEFT));
    in.shootPressed = IsKeyPressed(KEY_J) || IsKeyPressed(KEY_X) || IsKeyPressed(KEY_K) ||
                      (pad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_LEFT));

    in.pausePressed = IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P) ||
                      (pad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_MIDDLE_RIGHT));
    in.confirmPressed = IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER) ||
                        IsKeyPressed(KEY_SPACE) ||
                        (pad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN));
    in.cancelPressed = IsKeyPressed(KEY_ESCAPE) ||
                       (pad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_RIGHT));
    in.dashPressed = IsKeyPressed(KEY_LEFT_SHIFT) || IsKeyPressed(KEY_RIGHT_SHIFT) ||
                     (pad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_TRIGGER_1));
    in.switchPressed = IsKeyPressed(KEY_Q) ||
                       (pad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_TRIGGER_1));
    return in;
}

static void SaveShot(Game& g, const char* name)
{
    RenderTexture2D target = LoadRenderTexture((int)VW, (int)VH);
    SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);

    BeginTextureMode(target);
    ClearBackground(BLACK);
    g.Draw();
    EndTextureMode();

    Image shotImage = LoadImageFromTexture(target.texture);
    ImageFlipVertical(&shotImage);
    ImageResizeNN(&shotImage, (int)VW * 3, (int)VH * 3);
    std::string out = AssetRoot() + "/../screens/" + name + ".png";
    ExportImage(shotImage, out.c_str());
    UnloadImage(shotImage);

    UnloadRenderTexture(target);
    TraceLog(LOG_INFO, "IRON TIDE: wrote %s", out.c_str());
}

static int BossShotIndex(const std::string& name)
{
    struct Entry { const char* name; int index; };
    static const Entry table[] = {
        {"oldmule", 0}, {"stonemason", 1}, {"echohound", 2}, {"listener", 3},
        {"parrot", 4}, {"roughdraft", 5}, {"cinder", 6}, {"gunship", 7}, {"skua", 7},
        {"press9", 8}, {"registrar", 9}, {"tailor", 10}, {"tank", 11}, {"bulwark", 11},
        {"ferryman", 12}, {"lamplighter", 13}, {"quietmile", 14}, {"walker", 15}, {"lancer", 15},
        {"announcer", 16}, {"looper", 17}, {"cantor", 18}, {"choir", 19},
        {"archivist", 20}, {"mapper", 21}, {"okoro", 22}, {"mammoth", 23}, {"boss", 23},
        {"hollowsquad", 24}, {"voicehorizon", 25}, {"calf", 26}, {"faircopy", 27},
    };
    for (const Entry& e : table)
        if (name == e.name) return e.index;
    return -1;
}

static void SetupShot(Game& g, const std::string& name)
{
    g.settings.shake = false;
    g.skipStory = true;
    g.skipActCards = true;

    int bossShot = BossShotIndex(name);
    if (bossShot >= 0) {
        int act = bossShot / BOSSES_PER_ACT + 1;
        int slot = bossShot % BOSSES_PER_ACT;
        g.BeginAct(act);
        g.bossesBeaten = slot;
        g.bossesBeatenCommitted = slot;
        g.StartBossFight(bossShot);
        g.player.invuln = 0;
        g.player.hp = g.player.maxHp;
        g.player.pos = {g.arenaStart + 64.0f, 224.0f};
        g.player.facingRight = true;
        g.camX = g.arenaStart;
        g.fade = 0;
        g.boss.hp = g.boss.maxHp * 0.56f;
        g.boss.phase = 1;
        for (int i = 0; i < 24; i++) g.Update(1.0f / 60.0f, Input{});
        g.player.pos = {g.arenaStart + 64.0f, 224.0f};
        g.player.hp = g.player.maxHp;
        g.player.invuln = 0;
        g.camX = g.arenaStart;
        return;
    }

    if (name == "prologue" || name == "prologueatoll" || name == "prologuebeach" ||
        name == "prologuetitle") {
        g.skipStory = false;
        g.skipActCards = false;
        g.StartGame();
        if (name == "prologueatoll") g.prologueT = 9.5f;
        else if (name == "prologuebeach") g.prologueT = 15.0f;
        else if (name == "prologuetitle") g.prologueT = 19.2f;
        else g.prologueT = 3.6f;
        g.fade = 0;
    } else if (name == "menu") {
        g.scene = Scene::Menu;
        for (int i = 0; i < 90; i++) g.Update(1.0f / 60.0f, Input{});
    } else if (name == "results") {
        g.BeginAct(1);
        g.actTime = 142.3f;
        g.actDeaths = 1;
        g.score = 3250;
        g.resultsAct = 1;
        g.resultsNextAct = 2;
        g.scene = Scene::Results;
        g.clearTimer = 1.0f;
        g.fade = 0;
        g.player.pos = {g.level.bossTriggers[0].x + 120.0f, 224.0f};
        g.camX = g.level.bossTriggers[0].x - 8.0f;
    } else if (name == "settings") {
        g.scene = Scene::Settings;
        g.settingsReturn = Scene::Menu;
        g.settingsIndex = 1;
        for (int i = 0; i < 10; i++) g.Update(1.0f / 60.0f, Input{});
    } else if (name == "controls") {
        g.scene = Scene::Controls;
        g.controlsReturn = Scene::Menu;
        for (int i = 0; i < 10; i++) g.Update(1.0f / 60.0f, Input{});
    } else if (name == "act") {
        g.scene = Scene::ActCard;
        g.actIndex = 5;
        g.actTimer = 1.5f;
        g.fade = 0;
    } else if (name == "talk" || name == "talk3" || name == "talkrook" || name == "talkilya") {
        if (name == "talk3") {
            g.skipStory = false;
            g.skipActCards = true;
            g.BeginAct(3);
        } else if (name == "talkilya") {
            g.skipStory = false;
            g.skipActCards = true;
            g.BeginAct(4);
        } else {
            g.skipStory = true;
            g.skipActCards = true;
            g.StartGame();
            g.skipStory = false;
            g.StartDialogue(ActIntroLines(1), Scene::Play);
        }
        for (int i = 0; i < 20; i++) g.Update(1.0f / 60.0f, Input{});
        if (name == "talkrook") {
            g.dialogueIndex = 2;
            g.PrepareDialogueLine();
        }
        g.dialogueChars = 999;
        g.dialogueVoiced = 999;
        g.player.pos = {120, 224};
        g.camX = 0;
        g.fade = 0;
    } else if (name == "play" || name == "pause" || name == "mid" || name == "pit" || name == "exit") {
        g.StartGame();
        g.player.invuln = 0;
        if (name == "mid") {
            g.player.pos = {820, 224};
            g.camX = 660;
        } else if (name == "pit") {
            g.player.pos = {310, 224};
            g.camX = 170;
        } else if (name == "exit") {
            g.player.pos = {1010, 224};
            g.camX = 608;
        } else {
            g.player.pos = {470, 224};
            g.camX = 278;
        }
        for (int i = 0; i < 30; i++) g.Update(1.0f / 60.0f, Input{});
        g.player.hp = g.player.maxHp;
        g.player.invuln = 0;
        if (name == "play") {
            g.SpawnBullet({496, 200}, {520, 0}, 10, BulletKind::Player, true);
            g.SpawnBoom({496, 200}, 0.4f, true);
            g.player.shootCd = 0.1f;
        }
        if (name == "pause") {
            g.scene = Scene::Pause;
            g.menuIndex = 0;
        }
    } else if (name == "clear" || name == "congrats" || name == "lose") {
        g.BeginAct(7);
        g.bossesBeaten = 3;
        g.bossesBeatenCommitted = 3;
        g.StartBossFight((ACT_COUNT - 1) * BOSSES_PER_ACT + 3);
        g.scene = Scene::Clear;
        g.victory = name != "lose";
        g.camX = g.arenaStart;
        g.player.pos = {g.arenaStart + 84.0f, 224};
        g.player.invuln = 0;
        g.fade = 0;
        g.boss.hp = 400;
        g.boss.phase = 2;
        g.boss.active = g.victory;
        g.boss.dying = g.victory;
        g.boss.dead = false;
        g.boss.state = g.victory ? BossState::Dying : BossState::Idle;
        if (!g.victory) {
            g.player.dead = true;
            g.player.deathT = 0;
            g.tries = 0;
        }
        g.clearTimer = name == "clear" ? 3.4f : (name == "congrats" ? 1.2f : 1.6f);
        g.SpawnBoom({g.boss.pos.x, 140}, 1.0f);
        g.SpawnBoom({g.boss.pos.x - 40, 200}, 0.8f);
        g.SpawnBurst({g.boss.pos.x, 170}, {255, 200, 120, 255}, 20, 130, 100);
    }
}

struct DemoState {
    float jumpTimer = 0.6f;
    float dashTimer = 1.8f;
    float strafeTimer = 0.9f;
    float holdJump = 0.0f;
    float blocked = 0.0f;
    int strafeDir = 1;
};

static Input DemoInput(Game& g, float t, DemoState& s, float dt)
{
    Input in;
    if (s.holdJump > 0) s.holdJump -= dt;
    in.jump = s.holdJump > 0;

    if (g.boss.active && !g.boss.dying) {
        s.strafeTimer -= dt;
        if (s.strafeTimer <= 0) {
            s.strafeTimer = 0.9f + (float)(GetRandomValue(0, 30)) / 100.0f;
            s.strafeDir = -s.strafeDir;
        }
        float lo = g.arenaStart + 46.0f;
        float hi = g.arenaStart + 250.0f;
        bool goRight = s.strafeDir > 0;
        if (g.player.pos.x > hi) goRight = false;
        if (g.player.pos.x < lo) goRight = true;
        in.right = goRight;
        in.left = !goRight;
        in.shoot = true;
        s.jumpTimer -= dt;
        if (s.jumpTimer <= 0) {
            s.jumpTimer = 1.35f;
            in.jumpPressed = true;
            in.jump = true;
            s.holdJump = 0.24f;
        }
        s.dashTimer -= dt;
        if (s.dashTimer <= 0) {
            s.dashTimer = 2.9f;
            in.dashPressed = true;
        }
        return in;
    }
    if (g.boss.dying) return in;

    in.right = true;
    in.shoot = t > 0.5f;
    bool blockedNow = g.player.onGround && fabsf(g.player.vel.x) < 24.0f;
    s.blocked = blockedNow ? s.blocked + dt : 0.0f;
    bool gapAhead = g.player.onGround &&
                    !g.level.SolidAt(g.player.pos.x + 26.0f, g.player.pos.y + 8.0f) &&
                    !g.level.SolidAt(g.player.pos.x + 26.0f, g.player.pos.y + 24.0f);
    s.jumpTimer -= dt;
    if (g.player.onGround && (s.blocked > 0.04f || gapAhead || s.jumpTimer <= 0.0f)) {
        in.jumpPressed = true;
        in.jump = true;
        s.holdJump = 0.24f;
        s.jumpTimer = 1.4f;
        s.blocked = 0.0f;
    }
    s.dashTimer -= dt;
    if (s.dashTimer <= 0 && g.player.onGround && t > 1.0f) {
        s.dashTimer = 3.0f;
        in.dashPressed = true;
    }
    return in;
}

static int RecordGameplay(Game& g, const std::string& dir)
{
    _mkdir(dir.c_str());
    g.settings.shake = false;
    g.skipStory = true;
    g.skipActCards = true;
    g.StartGame();
    g.fade = 0;

    RenderTexture2D target = LoadRenderTexture((int)VW, (int)VH);
    SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);
    DemoState st;
    const float dt = 1.0f / 60.0f;
    float t = 0;
    int frame = 0;
    bool ended = false;
    while (frame < 30 * 45 && !ended) {
        for (int sub = 0; sub < 2; sub++) {
            Input in = DemoInput(g, t, st, dt);
            g.Update(dt, in);
            t += dt;
            if (g.actIndex != 1 || g.scene == Scene::Clear || g.scene == Scene::Menu) {
                ended = true;
                break;
            }
        }
        if (ended) break;

        BeginTextureMode(target);
        ClearBackground(BLACK);
        g.Draw();
        EndTextureMode();
        Image shot = LoadImageFromTexture(target.texture);
        ImageFlipVertical(&shot);
        char path[512];
        snprintf(path, sizeof(path), "%s/frame_%05d.png", dir.c_str(), frame);
        ExportImage(shot, path);
        UnloadImage(shot);
        frame++;
        if (frame % 60 == 0) TraceLog(LOG_INFO, "IRON TIDE: recorded %d frames", frame);
    }
    UnloadRenderTexture(target);
    TraceLog(LOG_INFO, "IRON TIDE: recording complete, %d frames (%.1f s)", frame, frame / 30.0f);
    return 0;
}

static int RecordPrologue(Game& g, const std::string& dir)
{
    _mkdir(dir.c_str());
    g.settings.shake = false;
    g.skipStory = false;
    g.skipActCards = false;
    g.StartGame();

    RenderTexture2D target = LoadRenderTexture((int)VW, (int)VH);
    SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);
    const float dt = 1.0f / 30.0f;
    int frame = 0;
    while (g.scene == Scene::Prologue && frame < 30 * 24) {
        g.Update(dt, Input{});
        if (g.scene != Scene::Prologue) break;
        BeginTextureMode(target);
        ClearBackground(BLACK);
        g.Draw();
        EndTextureMode();
        Image shot = LoadImageFromTexture(target.texture);
        ImageFlipVertical(&shot);
        char path[512];
        snprintf(path, sizeof(path), "%s/frame_%05d.png", dir.c_str(), frame);
        ExportImage(shot, path);
        UnloadImage(shot);
        frame++;
    }
    UnloadRenderTexture(target);
    TraceLog(LOG_INFO, "IRON TIDE: prologue recording complete, %d frames (%.1f s)", frame, frame / 30.0f);
    return 0;
}

static int RunSmoke(Game& g)
{
    int failures = 0;
    auto check = [&](bool ok, const char* name) {
        if (!ok) {
            failures++;
            TraceLog(LOG_WARNING, "smoke FAIL: %s", name);
        }
    };

    g.skipStory = true;
    g.skipActCards = true;
    g.StartGame();
    check(g.actIndex == 1 && g.scene == Scene::Play, "act1 starts in Play");
    check(g.level.theme == 0, "act1 shore theme");
    check(g.level.bossTriggers.size() == BOSSES_PER_ACT, "act1 has four boss triggers");
    check(g.level.checkpoints.size() == BOSSES_PER_ACT * 3, "act1 has 12 checkpoints");
    if (g.audio.ready) check(g.audio.currentBgm == BgmAct1, "act1 bgm selected");
    auto threePerBoss = [](const Level& l) {
        if ((int)l.checkpoints.size() != BOSSES_PER_ACT * 3) return false;
        std::vector<float> xs;
        for (const auto& cp : l.checkpoints) xs.push_back(cp.x);
        std::sort(xs.begin(), xs.end());
        for (size_t i = 1; i < xs.size(); i++)
            if (xs[i] - xs[i - 1] < 20.0f * TILE) return false;
        float prev = -1.0f;
        for (int i = 0; i < (int)l.bossTriggers.size(); i++) {
            std::vector<float> before;
            for (float x : xs)
                if (x > prev && x < l.bossTriggers[i].x) before.push_back(x);
            if (before.size() != 3) return false;
            if (l.bossTriggers[i].x - before.back() > 8.0f * TILE) return false;
            prev = l.bossTriggers[i].x;
        }
        return true;
    };
    auto enemyCount = [](const Level& l) {
        return (int)(l.grunts.size() + l.turrets.size() + l.drones.size());
    };
    check(threePerBoss(g.level), "act1 has 3 well-spaced checkpoints per boss");
    check(g.level.w >= 450, "act1 map is long");

    // Basic movement and jump.
    float startX = g.player.pos.x;
    for (int i = 0; i < 50; i++) {
        Input in;
        in.right = true;
        in.jump = i < 22;
        in.jumpPressed = i == 0;
        g.Update(1.0f / 60.0f, in);
    }
    check(g.player.pos.x > startX + 30.0f, "player moves right and jumps");

    // Full seven-act, 28-boss campaign.
    for (int act = 1; act <= ACT_COUNT; act++) {
        if (g.actIndex != act || g.scene != Scene::Play) g.BeginAct(act);
        check(g.actIndex == act && g.scene == Scene::Play, "act starts in Play");
        check(g.level.theme == act - 1, "each act has its own theme");
        check(g.level.bossTriggers.size() == BOSSES_PER_ACT, "each act has four boss triggers");
        check(g.level.checkpoints.size() == BOSSES_PER_ACT * 3, "each act has 12 checkpoints");
        check(threePerBoss(g.level), "each boss has 3 well-spaced checkpoints");
        check(g.level.w >= 450, "each act map is long");
        check(enemyCount(g.level) >= 40 + (act - 1) * 5, "each act has dense enemy placement");
        if (g.audio.ready) check(g.audio.currentBgm == act, "each act selects its bgm");
        for (int slot = 0; slot < BOSSES_PER_ACT; slot++) {
            if (g.scene == Scene::Clear) break;
            int idx = (act - 1) * BOSSES_PER_ACT + slot;
            if (g.actIndex != act || g.scene != Scene::Play) break;
            check(!g.boss.active && g.bossesBeaten == slot, "boss waits at its trigger");
            g.player.dead = false;
            g.player.hp = g.player.maxHp;
            g.player.invuln = 999.0f;
            Vector2 trig = g.level.bossTriggers[slot];
            g.player.pos = {trig.x + 2.0f, trig.y};
            g.camX = std::max(0.0f, trig.x - VW * 0.4f);
            g.Update(1.0f / 60.0f, Input{});
            bool started = g.boss.active && g.bossFight && g.boss.id == (BossId)idx;
            if (!started) TraceLog(LOG_WARNING, "smoke: boss %d did not start (act %d slot %d)", idx, act, slot);
            check(started, "boss triggers in order");
            if (!started) continue;
            g.player.invuln = 999.0f;
            g.player.hp = g.player.maxHp;
            g.boss.hp = 1.0f;
            g.SpawnBullet({g.boss.pos.x, g.boss.pos.y - 30.0f}, {0, 0}, 999,
                          BulletKind::Player, true);
            int guard = 0;
            if (slot < BOSSES_PER_ACT - 1) {
                while (g.actIndex == act && guard++ < 900 &&
                       !(g.bossesBeaten == slot + 1 && !g.boss.active))
                    g.Update(1.0f / 60.0f, Input{});
                if (!(g.actIndex == act && g.bossesBeaten == slot + 1 && !g.boss.active))
                    TraceLog(LOG_WARNING, "smoke: mini boss %d stalled (act %d slot %d, beaten %d, bossActive %d, dying %d, hp %.1f, scene %d)",
                             idx, act, slot, g.bossesBeaten, g.boss.active, g.boss.dying, g.boss.hp, (int)g.scene);
                check(g.actIndex == act && g.bossesBeaten == slot + 1 && !g.boss.active,
                      "mini boss defeat advances within the act");
            } else if (act < ACT_COUNT) {
                while (g.actIndex == act && guard++ < 900) g.Update(1.0f / 60.0f, Input{});
                check(g.actIndex == act + 1 && g.scene == Scene::Play,
                      "big boss defeat opens the next act");
            } else {
                while (g.scene != Scene::Clear && guard++ < 900) g.Update(1.0f / 60.0f, Input{});
                check(g.scene == Scene::Clear && g.victory, "fair copy defeat reaches victory");
            }
        }
    }

    for (int i = 0; i < 220; i++) g.Update(1.0f / 60.0f, Input{});
    Input clearKey;
    clearKey.confirmPressed = true;
    g.Update(1.0f / 60.0f, clearKey);
    check(g.scene == Scene::Menu, "victory returns to the menu");
    if (g.audio.ready) check(g.audio.currentBgm == BgmMenu, "menu bgm after victory");

    // Checkpoint-scoped enemy memory.
    g.BeginAct(1);
    check(!g.enemies.empty(), "act1 spawns enemies");
    int killedBefore = g.enemies.empty() ? -1 : g.enemies[0].id;
    if (!g.enemies.empty()) {
        g.enemies[0].active = true;
        g.SpawnBullet({g.enemies[0].pos.x, g.enemies[0].pos.y - 20}, {0, 0}, 999,
                      BulletKind::Player, true);
        g.Update(1.0f / 60.0f, Input{});
    }
    g.player.invuln = 999.0f;
    g.player.pos = {g.level.checkpoints[0].x + 12, g.level.checkpoints[0].y};
    g.Update(1.0f / 60.0f, Input{});
    int killedAfter = -1;
    for (auto& e : g.enemies) {
        if (e.alive && e.id != killedBefore) {
            e.active = true;
            killedAfter = e.id;
            g.SpawnBullet({e.pos.x, e.pos.y - 20}, {0, 0}, 999, BulletKind::Player, true);
            g.Update(1.0f / 60.0f, Input{});
            break;
        }
    }
    g.Respawn();
    bool beforePresent = false, afterPresent = false;
    for (auto& e : g.enemies) {
        if (e.id == killedBefore) beforePresent = true;
        if (e.id == killedAfter) afterPresent = true;
    }
    check(!beforePresent, "checkpoint keeps earlier kills dead");
    check(afterPresent, "checkpoint restores later kills");

    // Solid boss body.
    g.BeginAct(3);
    g.bossesBeaten = 0;
    g.StartBossFight((3 - 1) * BOSSES_PER_ACT);
    g.player.invuln = 999;
    g.player.pos = {g.boss.pos.x, 224};
    g.Update(1.0f / 60.0f, Input{});
    check(!CheckCollisionRecs(g.player.Hitbox(), g.boss.Hitbox()), "solid boss body");

    // Two-sided shockwave (Bulwark).
    g.BeginAct(3);
    g.bossesBeaten = 3;
    g.StartBossFight((3 - 1) * BOSSES_PER_ACT + 3);
    g.camX = g.arenaStart;
    g.player.invuln = 999;
    g.player.pos = {g.boss.pos.x + 90, 224};
    g.boss.state = BossState::StompWind;
    g.boss.timer = 0;
    g.Update(1.0f / 60.0f, Input{});
    bool shockRight = false;
    for (auto& b : g.bullets)
        if (b.kind == BulletKind::Shockwave && b.vel.x > 0) shockRight = true;
    check(shockRight, "two-sided shockwave");

    // Two-sided laser (Lancer).
    g.BeginAct(4);
    g.bossesBeaten = 3;
    g.StartBossFight((4 - 1) * BOSSES_PER_ACT + 3);
    g.camX = g.arenaStart;
    g.player.invuln = 999;
    g.player.pos = {g.boss.pos.x + 100, 224};
    g.player.invuln = 0;
    g.player.hp = 6;
    g.boss.laserRight = true;
    g.boss.state = BossState::Laser;
    g.boss.timer = 0.5f;
    int hpBeforeLaser = g.player.hp;
    g.Update(1.0f / 60.0f, Input{});
    check(g.player.hp < hpBeforeLaser, "two-sided laser");

    // Non-final death consumes exactly one try and respawns.
    g.BeginAct(1);
    g.tries = 3;
    g.player.hp = 1;
    g.player.invuln = 0;
    g.DamagePlayer(1);
    for (int i = 0; i < 110; i++) g.Update(1.0f / 60.0f, Input{});
    check(g.tries == 2 && g.scene == Scene::Play && g.player.hp == g.player.maxHp,
          "death costs one try and respawns");

    // Three-try loss flow.
    g.BeginAct(1);
    g.tries = 1;
    g.player.hp = 1;
    g.player.invuln = 0;
    g.DamagePlayer(1);
    for (int i = 0; i < 250; i++) g.Update(1.0f / 60.0f, Input{});
    bool lost = g.scene == Scene::Clear && !g.victory && g.tries == 0;
    Input lossKey;
    lossKey.confirmPressed = true;
    g.Update(1.0f / 60.0f, lossKey);
    check(lost && g.scene == Scene::Menu, "three-try loss flow");

    // Full story chain: prologue, act card, intro dialogue, play.
    g.skipStory = false;
    g.skipActCards = false;
    g.StartGame();
    check(g.scene == Scene::Prologue, "new game starts with the prologue");
    Input skipPrologue;
    skipPrologue.confirmPressed = true;
    g.Update(1.0f / 60.0f, skipPrologue);
    check(g.scene == Scene::ActCard, "prologue skips to the act card");

    g.StartGame();
    check(g.scene == Scene::Prologue, "prologue replays on a fresh start");
    int guard = 0;
    while (g.scene == Scene::Prologue && guard++ < 2000) g.Update(1.0f / 60.0f, Input{});
    check(g.scene == Scene::ActCard, "prologue auto-advances to the act card");
    for (int i = 0; i < 220; i++) g.Update(1.0f / 60.0f, Input{});
    check(g.scene == Scene::Dialogue, "act card leads to dialogue");
    guard = 0;
    while (g.scene == Scene::Dialogue && guard++ < 2400) {
        Input in;
        if (guard % 12 == 0) in.confirmPressed = true;
        g.Update(1.0f / 60.0f, in);
    }
    check(g.scene == Scene::Play && g.actIndex == 1, "intro dialogue leads to play");

    // Boss intro: dialogue holds the first mini-boss until the last line.
    g.skipActCards = true;
    g.player.invuln = 999;
    g.player.pos = {g.level.bossTriggers[0].x + 2.0f, g.level.bossTriggers[0].y};
    g.Update(1.0f / 60.0f, Input{});
    check(g.scene == Scene::Dialogue && !g.boss.active, "boss intro dialogue holds the fight");
    guard = 0;
    while (g.scene == Scene::Dialogue && guard++ < 2400) {
        Input in;
        if (guard % 12 == 0) in.confirmPressed = true;
        g.Update(1.0f / 60.0f, in);
    }
    check(g.scene == Scene::Play && g.boss.active && g.boss.id == BossId::OldMule,
          "boss starts after dialogue");

    // Every boss survives a short attack sample in each phase without leaving the arena.
    g.skipStory = true;
    g.skipActCards = true;
    for (int i = 0; i < BOSS_COUNT; i++) {
        int act = i / BOSSES_PER_ACT + 1;
        int slot = i % BOSSES_PER_ACT;
        g.BeginAct(act);
        g.bossesBeaten = slot;
        g.StartBossFight(i);
        g.camX = g.arenaStart;
        g.player.invuln = 999.0f;
        g.player.hp = g.player.maxHp;
        g.player.pos = {g.arenaStart + 60.0f, 224.0f};
        const BossDef& def = GetBossDef((BossId)i);
        int samples = def.big ? 3 : 2;
        for (int s = 0; s < samples; s++) {
            g.boss.hp = g.boss.maxHp * (s == 0 ? 0.9f : (s == 1 ? 0.4f : 0.2f));
            for (int f = 0; f < 40 && g.scene == Scene::Play; f++)
                g.Update(1.0f / 60.0f, Input{});
        }
        bool inArena = g.boss.pos.x >= g.arenaStart - 8.0f &&
                       g.boss.pos.x <= g.arenaStart + VW + 8.0f &&
                       g.boss.pos.y >= 0.0f && g.boss.pos.y <= 260.0f;
        if (!(g.boss.active && inArena))
            TraceLog(LOG_WARNING, "smoke: boss attack sample failed id=%d active=%d pos=(%.0f,%.0f) arena=%.0f scene=%d",
                     i, g.boss.active, g.boss.pos.x, g.boss.pos.y, g.arenaStart, (int)g.scene);
        check(g.boss.active && inArena, "boss attack sample stays valid");
    }

    // Procedural voices and all BGM tracks exist.
    if (g.audio.ready) {
        check(g.audio.voice[(int)Voice::Rook].frameCount > 0, "rook voice synth");
        check(g.audio.voice[(int)Voice::Kessler].frameCount > 0, "kessler voice synth");
        for (int i = 0; i < BgmCount; i++)
            check(g.audio.bgm[i].frameCount > 0, "bgm track loaded");
    } else {
        TraceLog(LOG_WARNING, "smoke: audio device unavailable, voice buffers not checked");
    }

    // Idle stability: grounded Rook must not micro-bounce.
    g.skipStory = true;
    g.skipActCards = true;
    g.StartGame();
    g.enemies.clear();
    for (int i = 0; i < 8; i++) g.Update(1.0f / 60.0f, Input{});
    Vector2 idlePos = g.player.pos;
    for (int i = 0; i < 120; i++) g.Update(1.0f / 60.0f, Input{});
    check(g.player.pos.x == idlePos.x && g.player.pos.y == idlePos.y, "idle player position is stable");

    // Dash (tested on the open boss-arena floor).
    g.BeginAct(1);
    g.enemies.clear();
    g.bossesBeaten = BOSSES_PER_ACT;
    g.player.pos = {g.level.bossTriggers[0].x + 32.0f, 224};
    g.camX = g.level.bossTriggers[0].x;
    for (int i = 0; i < 4; i++) g.Update(1.0f / 60.0f, Input{});
    float dashStart = g.player.pos.x;
    Input dashIn;
    dashIn.right = true;
    dashIn.dashPressed = true;
    g.Update(1.0f / 60.0f, dashIn);
    for (int i = 0; i < 8; i++) g.Update(1.0f / 60.0f, Input{});
    check(g.player.pos.x > dashStart + 30.0f && g.player.dashCd > 0.0f, "dash moves player with cooldown");

    // Salvage weapons and cycling.
    g.StartGame();
    g.enemies.clear();
    check(!g.player.unlocked[1] && !g.player.unlocked[2], "weapons start locked");
    check(g.weaponLabelT <= 0.0f, "gun name is hidden by default");
    g.GiveSalvage();
    check(g.player.unlocked[1] && g.player.weapon == 1, "first salvage unlocks scattergun");
    g.GiveSalvage();
    check(g.player.unlocked[2] && g.player.weapon == 2, "second salvage unlocks rail driver");
    g.bossesBeaten = BOSSES_PER_ACT;
    g.player.pos = {g.level.bossTriggers[0].x + 32.0f, 224};
    g.camX = g.level.bossTriggers[0].x;
    g.player.shootCd = 0;
    Input railIn;
    railIn.shoot = true;
    g.Update(1.0f / 60.0f, railIn);
    bool railFired = false;
    for (const auto& b : g.bullets) if (b.fromPlayer && b.style == 2) railFired = true;
    check(railFired, "rail driver fires piercing shot");
    Input cycleIn;
    cycleIn.switchPressed = true;
    g.Update(1.0f / 60.0f, cycleIn);
    check(g.player.weapon == 0, "weapon switch cycles to pulse rifle");
    check(g.weaponLabelT > 2.0f, "weapon switch shows gun name briefly");
    for (int i = 0; i < 180; i++) g.Update(1.0f / 60.0f, Input{});
    check(g.weaponLabelT <= 0.0f, "gun name hides after a short time");

    // Boss stagger.
    g.BeginAct(1);
    g.bossesBeaten = 0;
    g.StartBossFight(0);
    g.camX = g.arenaStart;
    g.player.invuln = 999;
    g.player.pos = {g.arenaStart + 60, 224};
    g.boss.stagger = 95.0f;
    Rectangle core = g.boss.Core();
    g.SpawnBullet({core.x + core.width * 0.5f, core.y + core.height * 0.5f}, {0, 0}, 10,
                  BulletKind::Player, true);
    g.Update(1.0f / 60.0f, Input{});
    check(g.boss.staggerT > 0.0f, "core hits trigger boss stagger");

    // Destructible crate + pickup and hazard tile damage.
    g.BeginAct(1);
    int crate = -1;
    for (int i = 0; i < (int)g.props.size(); i++)
        if (g.props[i].alive && g.props[i].kind == PropKind::Crate) { crate = i; break; }
    check(crate >= 0, "crates are placed");
    if (crate >= 0) {
        g.SpawnBullet({g.props[crate].pos.x, g.props[crate].pos.y - 8}, {0, 0}, 99,
                      BulletKind::Player, true);
        g.player.invuln = 999;
        g.Update(1.0f / 60.0f, Input{});
        check(!g.pickups.empty(), "breaking a crate drops a pickup");
    }
    g.BeginAct(3);
    bool foundHazard = false;
    for (int y = 0; y < g.level.h && !foundHazard; y++)
        for (int x = 0; x < g.level.w && !foundHazard; x++)
            if (g.level.rows[y][x] == 'H') {
                g.enemies.clear();
                g.player.invuln = 0;
                g.player.hp = 6;
                g.player.pos = {x * TILE + 8.0f, 224.0f};
                g.player.vel = {0, 0};
                g.Update(1.0f / 60.0f, Input{});
                check(g.player.hp < 6, "hazard tiles damage the player");
                foundHazard = true;
            }
    check(foundHazard, "act3 has hazard tiles");

    // Act results screen advances to the next act.
    g.BeginAct(1);
    g.scene = Scene::Results;
    g.resultsAct = 1;
    g.resultsNextAct = 2;
    g.clearTimer = 1.0f;
    Input resultsKey;
    resultsKey.confirmPressed = true;
    g.Update(1.0f / 60.0f, resultsKey);
    check(g.actIndex == 2 && g.scene == Scene::Play, "results screen advances to next act");

    // Boss Rush starts, chains bosses and heals between fights.
    g.StartBossRush();
    check(g.bossRush && g.boss.active && g.boss.id == BossId::OldMule && g.scene == Scene::Play,
          "boss rush starts");
    g.player.invuln = 999.0f;
    g.player.hp = g.player.maxHp;
    g.boss.hp = 1.0f;
    core = g.boss.Core();
    g.SpawnBullet({core.x + core.width * 0.5f, core.y + core.height * 0.5f}, {0, 0}, 999,
                  BulletKind::Player, true);
    int rushGuard = 0;
    while (rushGuard++ < 700 &&
           !(g.bossRush && g.boss.active && g.boss.id == BossId::Stonemason && !g.rushPending))
        g.Update(1.0f / 60.0f, Input{});
    check(g.bossRush && g.boss.active && g.boss.id == BossId::Stonemason,
          "boss rush chains to the next boss");
    g.bossRush = false;
    g.bossRushComplete = false;

    // Controls close on back only.
    g.skipStory = true;
    g.scene = Scene::Controls;
    g.controlsReturn = Scene::Menu;
    Input confirmOnly;
    confirmOnly.confirmPressed = true;
    g.Update(1.0f / 60.0f, confirmOnly);
    bool confirmIgnored = g.scene == Scene::Controls;
    Input backOnly;
    backOnly.cancelPressed = true;
    g.Update(1.0f / 60.0f, backOnly);
    check(confirmIgnored && g.scene == Scene::Menu, "controls close on back only");

    TraceLog(LOG_INFO, "smoke complete: %d failure(s)", failures);
    return failures ? 1 : 0;
}

int main(int argc, char** argv)
{
    std::string shot;
    std::string recordDir;
    std::string prologueDir;
    bool smoke = false;
    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--shot") == 0 && i + 1 < argc) shot = argv[++i];
        else if (std::strcmp(argv[i], "--record") == 0 && i + 1 < argc) recordDir = argv[++i];
        else if (std::strcmp(argv[i], "--record-prologue") == 0 && i + 1 < argc) prologueDir = argv[++i];
        else if (std::strcmp(argv[i], "--smoke") == 0) smoke = true;
    }

    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(1440, 810, "IRON TIDE");
    InitAssetRoot();
    SetWindowMinSize(480, 270);
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    Game game;
    if (!game.Init()) {
        CloseWindow();
        return 1;
    }

    if (!recordDir.empty()) {
        SetWindowSize(1440, 810);
        int rc = RecordGameplay(game, recordDir);
        game.Shutdown();
        CloseWindow();
        return rc;
    }

    if (!prologueDir.empty()) {
        SetWindowSize(1440, 810);
        int rc = RecordPrologue(game, prologueDir);
        game.Shutdown();
        CloseWindow();
        return rc;
    }

    if (!shot.empty()) {
        SetWindowSize(1440, 810);
        SetupShot(game, shot);
        SaveShot(game, shot.c_str());
        game.Shutdown();
        CloseWindow();
        return 0;
    }

    if (smoke) {
        int rc = RunSmoke(game);
        game.Shutdown();
        CloseWindow();
        return rc;
    }

    RenderTexture2D target = LoadRenderTexture((int)VW, (int)VH);
    SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);

    while (!WindowShouldClose() && !game.quit) {
        Input in = ReadInput();
        float dt = std::min(GetFrameTime(), 1.0f / 30.0f);
        if (IsKeyPressed(KEY_F11)) {
            game.settings.fullscreen = !game.settings.fullscreen;
            game.displayDirty = true;
        }
        game.Update(dt, in);
        game.audio.Update();

        BeginTextureMode(target);
        ClearBackground(BLACK);
        game.Draw();
        EndTextureMode();

        BeginDrawing();
        ClearBackground(BLACK);
        int ww = GetScreenWidth(), wh = GetScreenHeight();
        float scale = std::min((float)ww / VW, (float)wh / VH);
        if (scale >= 1.0f && std::fabs(scale - std::round(scale)) < 0.01f) scale = std::round(scale);
        float dw = VW * scale, dh = VH * scale;
        Rectangle src = {0, 0, VW, -VH};
        Rectangle dst = {(ww - dw) * 0.5f, (wh - dh) * 0.5f, dw, dh};
        DrawTexturePro(target.texture, src, dst, {0, 0}, 0, WHITE);
        EndDrawing();
    }

    UnloadRenderTexture(target);
    game.Shutdown();
    CloseWindow();
    return 0;
}
