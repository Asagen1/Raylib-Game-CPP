#pragma once
#include "raylib.h"
#include "entities.hpp"

struct Art {
    Texture2D playerIdle{}, playerRun[4]{}, playerJump{}, playerShoot{}, playerAimUp{};
    Texture2D grunt[ACT_COUNT][3]{}, turret[ACT_COUNT]{}, drone[ACT_COUNT]{};
    Texture2D boss[BOSS_COUNT]{};
    Texture2D tileGrass{}, tileDirt{}, tileMetal{}, tileCrate{}, tileConcrete{}, tileHazard{}, tilePipe{}, tileGlass{};
    Texture2D decoBarrel{}, decoSandbag{}, flag{};
    Texture2D bgSky{}, bgFar{}, bgMid{};
    Texture2D flash{}, explosion[5]{}, bullet{}, ebullet{}, missile{}, shell{}, dust{}, shockwave{}, spark{};
    Texture2D hudHp{}, hudTry{}, hudAmmo{}, cursor{}, logo{};
    Texture2D prologueSea{}, prologueAtoll{}, prologueBeach{}, prologueBoat{}, prologueWreck{};
    Texture2D portrait[8]{};
    Texture2D font{};

    bool Load();
    void Unload();
};
