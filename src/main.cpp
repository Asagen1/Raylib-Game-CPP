#include "game.hpp"
#include "paths.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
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

static void SetupShot(Game& g, const std::string& name)
{
    g.settings.shake = false;
    g.skipStory = true;
    g.skipActCards = true;

    if (name == "menu") {
        g.scene = Scene::Menu;
        for (int i = 0; i < 90; i++) g.Update(1.0f / 60.0f, Input{});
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
    } else if (name == "talk" || name == "talk3") {
        g.skipStory = false;
        g.skipActCards = true;
        if (name == "talk3") g.BeginAct(3);
        else g.StartGame();
        for (int i = 0; i < 20; i++) g.Update(1.0f / 60.0f, Input{});
        g.dialogueChars = 999;
        g.dialogueVoiced = 999;
        g.player.pos = {120, 224};
        g.camX = 0;
        g.fade = 0;
    } else if (name == "play" || name == "pause" || name == "mid" || name == "pit" ||
               name == "exit") {
        g.StartGame();
        g.player.invuln = 0;
        if (name == "mid") {
            g.player.pos = {620, 224};
            g.camX = 460;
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
    } else if (name == "gunship" || name == "tank" || name == "walker" || name == "boss") {
        int act = name == "gunship" ? 2 : name == "tank" ? 3 : name == "walker" ? 4 : 5;
        g.BeginAct(act);
        g.player.pos = {80, 224};
        g.player.invuln = 0;
        g.player.facingRight = true;
        g.player.hp = g.player.maxHp;
        g.fade = 0;
        g.camX = 0;
        g.boss.hp = g.boss.maxHp * 0.55f;
        g.boss.phase = 2;
        for (auto& e : g.enemies) e.active = true;
        if (g.boss.type == BossType::Mammoth || g.boss.type == BossType::Walker) {
            g.boss.state = BossState::Laser;
            g.boss.timer = 0.6f;
        } else if (g.boss.type == BossType::Tank) {
            g.boss.state = BossState::StompWind;
            g.boss.timer = 0.4f;
        } else {
            g.boss.state = BossState::Burst;
            g.boss.fired = 1;
            g.boss.timer = 0.1f;
        }
        g.SpawnBullet({100, 214}, {340, 0}, 10, BulletKind::Player, true);
        g.SpawnBoom({150, 160}, 0.9f);
        g.SpawnBurst({110, 180}, {255, 200, 120, 255}, 16, 150, 120);
    } else if (name == "clear" || name == "congrats" || name == "lose") {
        g.BeginAct(5);
        g.scene = Scene::Clear;
        g.victory = name != "lose";
        g.camX = 0;
        g.player.pos = {80, 224};
        g.player.invuln = 0;
        g.fade = 0;
        g.boss.Reset(BossType::Mammoth, {272, 224}, 0);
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
        g.SpawnBoom({282, 140}, 1.0f);
        g.SpawnBoom({240, 200}, 0.8f);
        g.SpawnBurst({260, 170}, {255, 200, 120, 255}, 20, 130, 100);
    }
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
    check(g.level.theme == 0 && g.level.hasExit, "act1 shore map and exit");
    if (g.audio.ready) check(g.audio.currentBgm == BgmAct1, "act1 bgm selected");

    // Act I run: move, jump, shoot, then reach the checkpoint and the exit.
    for (int frame = 0; frame < 240; frame++) {
        Input in;
        in.right = true;
        in.shoot = true;
        in.jump = (frame % 50) < 22;
        in.jumpPressed = (frame % 50) == 0;
        g.Update(1.0f / 60.0f, in);
    }
    check(!g.level.checkpoints.empty(), "act1 has a checkpoint");
    if (!g.level.checkpoints.empty()) {
        g.player.pos = {g.level.checkpoints[0].x + 4, 224};
        g.Update(1.0f / 60.0f, Input{});
        check(g.checkpoint.x >= g.level.checkpoints[0].x - 4, "checkpoint commits");
    }
    int act1Width = g.level.w;
    g.player.pos = {g.level.exitPos.x, 224};
    g.Update(1.0f / 60.0f, Input{});
    check(g.actIndex == 2 && g.scene == Scene::Play, "act1 exit opens act2");
    check(g.level.theme == 1 && g.boss.type == BossType::Gunship && g.boss.active,
          "act2 storm arena and gunship");

    int widths[6] = {0, 0, 0, 0, 0, 0};
    int themes[6] = {0, 0, 0, 0, 0, 0};
    widths[1] = act1Width;
    themes[1] = 0;

    for (int act = 2; act <= 5; act++) {
        check(g.actIndex == act && g.scene == Scene::Play, "act advances");
        check(g.boss.active && g.bossFight, "boss active at act start");
        if (g.audio.ready) check(g.audio.currentBgm == act, "act bgm selected");
        widths[act] = g.level.w;
        themes[act] = g.level.theme;
        g.player.invuln = 999;
        g.boss.hp = 1;
        g.SpawnBullet({g.boss.pos.x, g.boss.pos.y - 40}, {0, 0}, 999,
                      BulletKind::Player, true);
        int guard = 0;
        while (g.actIndex == act && guard++ < 500) g.Update(1.0f / 60.0f, Input{});
        if (act < 5) check(g.actIndex == act + 1, "boss defeat opens next act");
        else check(g.scene == Scene::Clear && g.victory, "mammoth defeat reaches victory");
    }
    for (int act = 2; act <= 5; act++)
        check(themes[act] == act - 1, "each boss act has its own theme");
    check(widths[1] > widths[2], "act1 is a run map, bosses are arenas");

    for (int i = 0; i < 220; i++) g.Update(1.0f / 60.0f, Input{});
    Input clearKey;
    clearKey.confirmPressed = true;
    g.Update(1.0f / 60.0f, clearKey);
    check(g.scene == Scene::Menu, "victory returns to the menu");
    if (g.audio.ready) check(g.audio.currentBgm == BgmMenu, "menu bgm after victory");

    // Checkpoint-scoped enemy memory.
    g.StartGame();
    check(!g.enemies.empty(), "act1 spawns enemies");
    int killedBefore = g.enemies.empty() ? -1 : g.enemies[0].id;
    if (!g.enemies.empty()) {
        g.enemies[0].active = true;
        g.SpawnBullet({g.enemies[0].pos.x, g.enemies[0].pos.y - 20}, {0, 0}, 999,
                      BulletKind::Player, true);
        g.Update(1.0f / 60.0f, Input{});
    }
    g.player.pos = {g.level.checkpoints[0].x + 12, 224};
    g.Update(1.0f / 60.0f, Input{});  // commits the kills so far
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
    TraceLog(LOG_INFO, "memory: beforeCheckpoint=%d afterCheckpoint=%d",
             beforePresent, afterPresent);

    // Solid boss body.
    g.BeginAct(3);
    g.player.invuln = 999;
    g.player.pos = {g.boss.pos.x, 224};
    g.Update(1.0f / 60.0f, Input{});
    check(!CheckCollisionRecs(g.player.Hitbox(), g.boss.Hitbox()), "solid boss body");
    TraceLog(LOG_INFO, "boss body: playerX=%.0f bossX=%.0f", g.player.pos.x, g.boss.pos.x);

    // Two-sided shockwave.
    g.BeginAct(3);
    g.player.invuln = 999;
    g.player.pos = {g.boss.pos.x + 90, 224};
    g.boss.state = BossState::StompWind;
    g.boss.timer = 0;
    g.Update(1.0f / 60.0f, Input{});
    bool shockRight = false;
    for (auto& b : g.bullets)
        if (b.kind == BulletKind::Shockwave && b.vel.x > 0) shockRight = true;
    check(shockRight, "two-sided shockwave");

    // Two-sided laser.
    g.BeginAct(4);
    g.player.pos = {g.boss.pos.x + 90, 224};
    g.player.invuln = 0;
    g.player.hp = 6;
    g.boss.laserRight = true;
    g.boss.state = BossState::Laser;
    g.boss.timer = 0.5f;
    int hpBeforeLaser = g.player.hp;
    g.Update(1.0f / 60.0f, Input{});
    check(g.player.hp < hpBeforeLaser, "two-sided laser");
    TraceLog(LOG_INFO, "laser: before=%d after=%d", hpBeforeLaser, g.player.hp);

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

    // Full story chain: act card, intro dialogue, play.
    g.skipStory = false;
    g.skipActCards = false;
    g.StartGame();
    check(g.scene == Scene::ActCard, "act card shows on start");
    for (int i = 0; i < 220; i++) g.Update(1.0f / 60.0f, Input{});
    check(g.scene == Scene::Dialogue, "act card leads to dialogue");
    int guard = 0;
    while (g.scene == Scene::Dialogue && guard++ < 1200) {
        Input in;
        if (guard % 16 == 0) in.confirmPressed = true;
        g.Update(1.0f / 60.0f, in);
    }
    check(g.scene == Scene::Play && g.actIndex == 1, "intro dialogue leads to play");

    // Boss intro: dialogue holds the fight until the last line.
    g.skipActCards = true;
    g.BeginAct(2);
    check(g.scene == Scene::Dialogue, "boss intro dialogue");
    guard = 0;
    while (g.scene == Scene::Dialogue && guard++ < 900) {
        Input in;
        if (guard % 16 == 0) in.confirmPressed = true;
        g.Update(1.0f / 60.0f, in);
    }
    check(g.scene == Scene::Play && g.boss.active && g.bossFight,
          "boss starts after dialogue");

    // Procedural voices exist.
    if (g.audio.ready) {
        check(g.audio.voice[(int)Voice::Rook].frameCount > 0, "rook voice synth");
        check(g.audio.voice[(int)Voice::Kessler].frameCount > 0, "kessler voice synth");
        for (int i = 0; i < BgmCount; i++)
            check(g.audio.bgm[i].frameCount > 0, "bgm track loaded");
    } else {
        TraceLog(LOG_WARNING, "smoke: audio device unavailable, voice buffers not checked");
    }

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
    bool smoke = false;
    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "--shot") == 0 && i + 1 < argc) shot = argv[++i];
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

    double acc = 0;
    const double step = 1.0 / 60.0;

    while (!WindowShouldClose() && !game.quit) {
        Input in = ReadInput();
        acc += std::min((double)GetFrameTime(), 0.25);
        while (acc >= step) {
            game.Update((float)step, in);
            in.ClearPressed();
            acc -= step;
            if (game.quit) break;
        }
        game.audio.Update();

        BeginTextureMode(target);
        ClearBackground(BLACK);
        game.Draw();
        EndTextureMode();

        BeginDrawing();
        ClearBackground(BLACK);
        float sw = (float)GetScreenWidth();
        float sh = (float)GetScreenHeight();
        float fit = std::min(sw / VW, sh / VH);
        float scale = std::max(1.0f, floorf(fit));
        float dw = VW * scale;
        float dh = VH * scale;
        if (dw > sw || dh > sh) {
            dw = VW * fit;
            dh = VH * fit;
        }
        Rectangle src = {0, 0, VW, -VH};
        Rectangle dst = {(sw - dw) / 2, (sh - dh) / 2, dw, dh};
        DrawTexturePro(target.texture, src, dst, {0, 0}, 0, WHITE);
        EndDrawing();
    }

    UnloadRenderTexture(target);
    game.Shutdown();
    CloseWindow();
    return 0;
}
