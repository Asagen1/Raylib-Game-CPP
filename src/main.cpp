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

    if (name == "menu") {
        g.scene = Scene::Menu;
        for (int i = 0; i < 90; i++) g.Update(1.0f / 60.0f, Input{});
    } else if (name == "settings") {
        g.scene = Scene::Settings;
        g.settingsReturn = Scene::Menu;
        g.settingsIndex = 1;
        for (int i = 0; i < 10; i++) g.Update(1.0f / 60.0f, Input{});
    } else if (name == "play" || name == "pause" || name == "mid" || name == "pit") {
        g.StartGame();
        g.player.invuln = 0;
        if (name == "mid") {
            g.player.pos = {1700, 224};
            g.camX = 1508;
        } else if (name == "pit") {
            g.player.pos = {900, 224};
            g.camX = 708;
        } else {
            g.player.pos = {600, 224};
            g.camX = 408;
        }
        for (int i = 0; i < 30; i++) g.Update(1.0f / 60.0f, Input{});
        if (name == "play") {
            g.SpawnBullet({626, 200}, {520, 0}, 10, BulletKind::Player, true);
            g.SpawnBoom({626, 200}, 0.4f, true);
            g.player.shootCd = 0.1f;
        }
        if (name == "pause") {
            g.scene = Scene::Pause;
            g.menuIndex = 0;
        }
    } else if (name == "boss") {
        g.StartGame();
        g.bossFight = true;
        g.boss.active = true;
        g.boss.pos = {2760, 224};
        g.boss.hp = 330;
        g.boss.phase = 2;
        g.boss.state = BossState::Laser;
        g.boss.timer = 0.6f;
        g.player.pos = {2480, 224};
        g.player.invuln = 0;
        g.fade = 0;
        g.player.facingRight = true;
        g.camX = 2400;
        g.SpawnBullet({2570, 214}, {340, 0}, 10, BulletKind::Player, true);
        g.SpawnBoom({2650, 150}, 0.9f);
        g.SpawnBoom({2700, 200}, 0.7f);
        g.SpawnBurst({2620, 180}, {255, 200, 120, 255}, 16, 150, 120);
    } else if (name == "clear") {
        g.StartGame();
        g.scene = Scene::Clear;
        g.camX = 2400;
        g.clearTimer = 1.4f;
        for (int i = 0; i < 50; i++) g.Update(1.0f / 60.0f, Input{});
    }
}

static int RunSmoke(Game& g)
{
    g.StartGame();
    for (int frame = 0; frame < 1800; frame++) {
        Input in;
        in.right = true;
        in.shoot = true;
        in.shootPressed = true;
        in.jump = (frame % 50) < 22;
        in.jumpPressed = (frame % 50) == 0;
        if (frame == 620) g.player.pos = {2360, 224};
        if (frame == 700) g.player.pos = {2440, 224};
        g.Update(1.0f / 60.0f, in);
        if (frame % 300 == 0)
            TraceLog(LOG_INFO, "smoke %d scene=%d hp=%d boss=%.0f", frame, (int)g.scene,
                     g.player.hp, g.boss.hp);
    }
    TraceLog(LOG_INFO, "smoke complete");

    // deterministic boss death -> clear -> menu flow
    g.StartGame();
    g.player.pos = {2500, 224};
    g.bossFight = true;
    g.boss.Reset({2760, 224});
    g.boss.hp = 1;
    g.SpawnBullet({2760, 140}, {0, 0}, 10, BulletKind::Player, true);
    int lastScene = (int)g.scene;
    for (int i = 0; i < 700; i++) {
        g.Update(1.0f / 60.0f, Input{});
        if ((int)g.scene != lastScene) {
            TraceLog(LOG_INFO, "flow: scene %d -> %d at frame %d", lastScene, (int)g.scene, i);
            lastScene = (int)g.scene;
        }
    }
    TraceLog(LOG_INFO, "flow end scene=%d", (int)g.scene);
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
