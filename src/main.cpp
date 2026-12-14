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
    } else if (name == "play" || name == "pause" || name == "mid" || name == "pit") {
        g.StartGame();
        g.player.invuln = 0;
        if (name == "mid") {
            g.bossDefeated = (int)g.level.bossTriggers.size();
            g.player.pos = {2100, 224};
            g.camX = 1908;
        } else if (name == "pit") {
            g.player.pos = {780, 224};
            g.camX = 588;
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
        g.StartGame();
        float arena = name == "gunship" ? 1440.0f
                    : name == "tank" ? 2880.0f
                    : name == "walker" ? 4320.0f : 5760.0f;
        BossType type = name == "gunship" ? BossType::Gunship
                      : name == "tank" ? BossType::Tank
                      : name == "walker" ? BossType::Walker : BossType::Mammoth;
        g.bossFight = true;
        g.arenaStart = arena;
        Vector2 bp = {arena + 272, type == BossType::Gunship ? 150.0f : 224.0f};
        g.boss.Reset(type, bp, arena);
        g.boss.hp = g.boss.maxHp * 0.55f;
        g.boss.phase = 2;
        g.player.pos = {arena + 80, 224};
        g.player.invuln = 0;
        g.player.facingRight = true;
        g.fade = 0;
        g.camX = arena;
        if (type == BossType::Mammoth || type == BossType::Walker) {
            g.boss.state = BossState::Laser;
            g.boss.timer = 0.6f;
        } else if (type == BossType::Tank) {
            g.boss.state = BossState::StompWind;
            g.boss.timer = 0.4f;
        } else {
            g.boss.state = BossState::Burst;
            g.boss.fired = 1;
            g.boss.timer = 0.1f;
        }
        g.SpawnBullet({arena + 95, 214}, {340, 0}, 10, BulletKind::Player, true);
        g.SpawnBoom({arena + 150, 160}, 0.9f);
        g.SpawnBurst({arena + 100, 180}, {255, 200, 120, 255}, 16, 150, 120);
    } else if (name == "clear" || name == "congrats" || name == "lose") {
        g.StartGame();
        g.scene = Scene::Clear;
        g.victory = name != "lose";
        g.camX = 5760;
        g.player.pos = {5900, 224};
        g.player.invuln = 0;
        g.fade = 0;
        g.boss.Reset(BossType::Mammoth, {6032, 224}, 5760);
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
        g.SpawnBoom({6000, 140}, 1.0f);
        g.SpawnBoom({5940, 200}, 0.8f);
        g.SpawnBurst({5960, 170}, {255, 200, 120, 255}, 20, 130, 100);
    }
}

static int RunSmoke(Game& g)
{
    g.skipActCards = true;
    g.StartGame();
    for (int frame = 0; frame < 1800; frame++) {
        Input in;
        in.right = true;
        in.shoot = true;
        in.shootPressed = true;
        in.jump = (frame % 50) < 22;
        in.jumpPressed = (frame % 50) == 0;
        if (frame == 620) g.player.pos = {1448, 224};
        g.Update(1.0f / 60.0f, in);
        if (frame % 300 == 0)
            TraceLog(LOG_INFO, "smoke %d scene=%d hp=%d boss=%.0f", frame, (int)g.scene,
                     g.player.hp, g.boss.hp);
    }
    TraceLog(LOG_INFO, "smoke complete");

    // campaign: trigger and kill all four bosses, then the victory screens
    g.StartGame();
    g.player.invuln = 999;
    for (int i = 0; i < 4; i++) {
        g.player.pos = {g.level.bossTriggers[i].x + 30, 224};
        g.Update(1.0f / 60.0f, Input{});
        if (!g.bossFight) TraceLog(LOG_WARNING, "campaign: boss %d did not trigger", i);
        g.boss.hp = 1;
        g.SpawnBullet({g.boss.pos.x, g.boss.pos.y - 60}, {0, 0}, 10, BulletKind::Player, true);
        int guard = 0;
        while (g.bossDefeated == i && guard++ < 400) g.Update(1.0f / 60.0f, Input{});
        TraceLog(LOG_INFO, "campaign: boss %d defeated=%d scene=%d frames=%d", i,
                 g.bossDefeated, (int)g.scene, guard);
    }
    for (int i = 0; i < 400; i++) g.Update(1.0f / 60.0f, Input{});
    Input press;
    press.confirmPressed = true;
    g.Update(1.0f / 60.0f, press);
    TraceLog(LOG_INFO, "campaign end scene=%d", (int)g.scene);

    // checkpoint-scoped enemy memory
    g.StartGame();
    bool activeAtStart = false;
    for (auto& e : g.enemies) activeAtStart = activeAtStart || e.active;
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
    TraceLog(LOG_INFO, "memory: activeAtStart=%d beforeCheckpoint=%d afterCheckpoint=%d",
             activeAtStart, beforePresent, afterPresent);

    // boss lockout: the next lane must not activate while a boss lives
    g.StartGame();
    g.player.invuln = 999;
    g.player.pos = {1900, 224};
    g.Update(1.0f / 60.0f, Input{});
    for (int i = 0; i < 120; i++) g.Update(1.0f / 60.0f, Input{});
    bool lockoutNext = true;
    for (auto& e : g.enemies) {
        if (e.pos.x > g.arenaStart + 500 && e.pos.x < g.arenaStart + 700 && e.active)
            lockoutNext = false;
    }
    TraceLog(LOG_INFO, "boss lockout: fight=%d nextLaneActive=%d", g.bossFight, !lockoutNext);

    // solid boss body
    g.StartGame();
    g.bossDefeated = 1;
    g.player.invuln = 999;
    g.player.pos = {3152, 224};
    g.Update(1.0f / 60.0f, Input{});
    bool insideBoss = CheckCollisionRecs(g.player.Hitbox(), g.boss.Hitbox());
    TraceLog(LOG_INFO, "boss body: overlapAfterPush=%d playerX=%.0f", insideBoss,
             g.player.pos.x);

    // shockwave must chase the player to the right
    g.StartGame();
    g.bossDefeated = 1;
    g.bossFight = true;
    g.arenaStart = 2880;
    g.player.pos = {3350, 224};
    g.camX = 2880;
    g.boss.Reset(BossType::Tank, {3152, 224}, 2880);
    g.boss.state = BossState::StompWind;
    g.boss.timer = 0;
    g.Update(1.0f / 60.0f, Input{});
    bool shockRight = false;
    for (auto& b : g.bullets)
        if (b.kind == BulletKind::Shockwave && b.vel.x > 0) shockRight = true;
    TraceLog(LOG_INFO, "two-sided attack: rightShockwave=%d", shockRight);

    // laser must also sweep toward the right
    g.StartGame();
    g.bossDefeated = 2;
    g.bossFight = true;
    g.arenaStart = 4320;
    g.camX = 4320;
    g.player.pos = {4720, 224};
    g.player.invuln = 0;
    g.player.hp = 6;
    g.boss.Reset(BossType::Walker, {4592, 224}, 4320);
    g.boss.laserRight = true;
    g.boss.state = BossState::Laser;
    g.boss.timer = 0.5f;
    int hpBeforeLaser = g.player.hp;
    g.Update(1.0f / 60.0f, Input{});
    TraceLog(LOG_INFO, "two-sided laser: before=%d after=%d", hpBeforeLaser, g.player.hp);

    // non-final death consumes exactly one try
    g.StartGame();
    g.tries = 3;
    g.player.hp = 1;
    g.player.invuln = 0;
    g.DamagePlayer(1);
    for (int i = 0; i < 110; i++) g.Update(1.0f / 60.0f, Input{});
    TraceLog(LOG_INFO, "respawn: tries=%d scene=%d hp=%d", g.tries, (int)g.scene, g.player.hp);

    // three-try loss flow
    g.StartGame();
    g.tries = 1;
    g.player.hp = 1;
    g.player.invuln = 0;
    g.DamagePlayer(1);
    for (int i = 0; i < 250; i++) g.Update(1.0f / 60.0f, Input{});
    bool lost = g.scene == Scene::Clear && !g.victory && g.tries == 0;
    Input lossKey;
    lossKey.confirmPressed = true;
    g.Update(1.0f / 60.0f, lossKey);
    TraceLog(LOG_INFO, "loss: tries=%d lostScreen=%d afterKeyScene=%d", g.tries, lost,
             (int)g.scene);

    // act card auto-advance
    g.skipActCards = false;
    g.StartGame();
    bool actShown = g.scene == Scene::ActCard;
    for (int i = 0; i < 220; i++) g.Update(1.0f / 60.0f, Input{});
    TraceLog(LOG_INFO, "act card: shown=%d advanced=%d", actShown, g.scene == Scene::Play);
    g.skipActCards = true;

    // controls close on back only
    g.scene = Scene::Controls;
    g.controlsReturn = Scene::Menu;
    Input confirmOnly;
    confirmOnly.confirmPressed = true;
    g.Update(1.0f / 60.0f, confirmOnly);
    bool confirmIgnored = g.scene == Scene::Controls;
    Input backOnly;
    backOnly.cancelPressed = true;
    g.Update(1.0f / 60.0f, backOnly);
    TraceLog(LOG_INFO, "controls: confirmIgnored=%d backScene=%d", confirmIgnored,
             (int)g.scene);
    return 0;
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
