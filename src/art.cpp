#include "art.hpp"
#include "paths.hpp"

static Texture2D LoadOne(const char* name, bool& ok)
{
    std::string path = Asset(TextFormat("%s.png", name));
    Texture2D t = LoadTexture(path.c_str());
    if (t.id == 0) {
        TraceLog(LOG_WARNING, "IRON TIDE: missing asset %s.png", name);
        ok = false;
    } else {
        SetTextureFilter(t, TEXTURE_FILTER_POINT);
    }
    return t;
}

static Texture2D LoadOptional(const char* name)
{
    std::string path = Asset(TextFormat("%s.png", name));
    Texture2D t = LoadTexture(path.c_str());
    if (t.id != 0) SetTextureFilter(t, TEXTURE_FILTER_POINT);
    return t;
}

bool Art::Load()
{
    bool ok = true;
    playerIdle = LoadOne("player_idle", ok);
    playerRun[0] = LoadOne("player_run0", ok);
    playerRun[1] = LoadOne("player_run1", ok);
    playerRun[2] = LoadOne("player_run2", ok);
    playerRun[3] = LoadOne("player_run3", ok);
    playerJump = LoadOne("player_jump", ok);
    playerShoot = LoadOne("player_shoot", ok);
    playerAimUp = LoadOne("player_aimup", ok);

    for (int act = 0; act < ACT_COUNT; act++) {
        grunt[act][0] = LoadOne(TextFormat("grunt_a%d_walk0", act + 1), ok);
        grunt[act][1] = LoadOne(TextFormat("grunt_a%d_walk1", act + 1), ok);
        grunt[act][2] = LoadOne(TextFormat("grunt_a%d_shoot", act + 1), ok);
        turret[act] = LoadOne(TextFormat("turret_a%d", act + 1), ok);
        drone[act] = LoadOne(TextFormat("drone_a%d", act + 1), ok);
    }
    for (int i = 0; i < BOSS_COUNT; i++)
        boss[i] = LoadOne(BossTextureFile((BossId)i), ok);

    tileGrass = LoadOne("tile_grass", ok);
    tileDirt = LoadOne("tile_dirt", ok);
    tileMetal = LoadOne("tile_metal", ok);
    tileCrate = LoadOne("tile_crate", ok);
    tileConcrete = LoadOne("tile_concrete", ok);
    tileHazard = LoadOne("tile_hazard", ok);
    tilePipe = LoadOne("tile_pipe", ok);
    tileGlass = LoadOne("tile_glass", ok);

    decoBarrel = LoadOne("deco_barrel", ok);
    decoSandbag = LoadOne("deco_sandbag", ok);
    flag = LoadOne("flag", ok);

    bgSky = LoadOne("bg_sky", ok);
    bgFar = LoadOne("bg_far", ok);
    bgMid = LoadOne("bg_mid", ok);

    flash = LoadOne("fx_flash", ok);
    for (int i = 0; i < 5; i++) explosion[i] = LoadOne(TextFormat("fx_explosion%d", i), ok);
    bullet = LoadOne("fx_bullet", ok);
    ebullet = LoadOne("fx_ebullet", ok);
    missile = LoadOne("fx_missile", ok);
    shell = LoadOne("fx_shell", ok);
    dust = LoadOne("fx_dust", ok);
    shockwave = LoadOne("fx_shockwave", ok);
    spark = LoadOne("fx_spark", ok);

    hudHp = LoadOne("hud_hp", ok);
    hudTry = LoadOne("hud_try", ok);
    hudAmmo = LoadOne("hud_ammo", ok);
    cursor = LoadOne("cursor", ok);
    logo = LoadOne("logo", ok);

    prologueSea = LoadOne("prologue_sea", ok);
    prologueAtoll = LoadOne("prologue_atoll", ok);
    prologueBeach = LoadOne("prologue_beach", ok);
    prologueBoat = LoadOne("prologue_boat", ok);
    prologueWreck = LoadOne("prologue_wreck", ok);

    // Portraits are optional. A missing portrait simply draws no card so the
    // game still runs while replacement character art is being made.
    static const char* portraitNames[8] = {
        "portrait_rook", "portrait_vale", "portrait_mara", "portrait_dax",
        "portrait_ilya", "portrait_kessler", "portrait_warden", "portrait_core"
    };
    for (int i = 0; i < 8; i++) portrait[i] = LoadOptional(portraitNames[i]);

    font = LoadOne("font", ok);
    return ok;
}

void Art::Unload()
{
    UnloadTexture(playerIdle);
    for (auto& t : playerRun) UnloadTexture(t);
    UnloadTexture(playerJump);
    UnloadTexture(playerShoot);
    UnloadTexture(playerAimUp);
    for (auto& skin : grunt)
        for (auto& t : skin) UnloadTexture(t);
    for (auto& t : turret) UnloadTexture(t);
    for (auto& t : drone) UnloadTexture(t);
    for (auto& t : boss) if (t.id != 0) UnloadTexture(t);
    UnloadTexture(tileGrass);
    UnloadTexture(tileDirt);
    UnloadTexture(tileMetal);
    UnloadTexture(tileCrate);
    UnloadTexture(tileConcrete);
    UnloadTexture(tileHazard);
    UnloadTexture(tilePipe);
    UnloadTexture(tileGlass);
    UnloadTexture(decoBarrel);
    UnloadTexture(decoSandbag);
    UnloadTexture(flag);
    UnloadTexture(bgSky);
    UnloadTexture(bgFar);
    UnloadTexture(bgMid);
    UnloadTexture(flash);
    for (auto& t : explosion) UnloadTexture(t);
    UnloadTexture(bullet);
    UnloadTexture(ebullet);
    UnloadTexture(missile);
    UnloadTexture(shell);
    UnloadTexture(dust);
    UnloadTexture(shockwave);
    UnloadTexture(spark);
    UnloadTexture(hudHp);
    UnloadTexture(hudTry);
    UnloadTexture(hudAmmo);
    UnloadTexture(cursor);
    UnloadTexture(logo);
    UnloadTexture(prologueSea);
    UnloadTexture(prologueAtoll);
    UnloadTexture(prologueBeach);
    UnloadTexture(prologueBoat);
    UnloadTexture(prologueWreck);
    for (auto& t : portrait) if (t.id != 0) UnloadTexture(t);
    UnloadTexture(font);
}
