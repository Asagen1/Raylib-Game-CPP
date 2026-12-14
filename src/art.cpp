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

    grunt[0] = LoadOne("grunt_walk0", ok);
    grunt[1] = LoadOne("grunt_walk1", ok);
    grunt[2] = LoadOne("grunt_shoot", ok);
    turret = LoadOne("turret", ok);
    drone = LoadOne("drone", ok);
    bossGunship = LoadOne("boss_gunship", ok);
    bossTank = LoadOne("boss_tank", ok);
    bossWalker = LoadOne("boss_walker", ok);
    bossMammoth = LoadOne("boss_mammoth", ok);

    tileGrass = LoadOne("tile_grass", ok);
    tileDirt = LoadOne("tile_dirt", ok);
    tileMetal = LoadOne("tile_metal", ok);
    tileCrate = LoadOne("tile_crate", ok);
    tileConcrete = LoadOne("tile_concrete", ok);
    tileHazard = LoadOne("tile_hazard", ok);
    tilePipe = LoadOne("tile_pipe", ok);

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
    for (auto& t : grunt) UnloadTexture(t);
    UnloadTexture(turret);
    UnloadTexture(drone);
    UnloadTexture(bossGunship);
    UnloadTexture(bossTank);
    UnloadTexture(bossWalker);
    UnloadTexture(bossMammoth);
    UnloadTexture(tileGrass);
    UnloadTexture(tileDirt);
    UnloadTexture(tileMetal);
    UnloadTexture(tileCrate);
    UnloadTexture(tileConcrete);
    UnloadTexture(tileHazard);
    UnloadTexture(tilePipe);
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
    UnloadTexture(font);
}
