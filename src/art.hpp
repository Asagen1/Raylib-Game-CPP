#pragma once
#include "raylib.h"

struct Art {
    Texture2D playerIdle{}, playerRun[4]{}, playerJump{}, playerShoot{}, playerAimUp{};
    Texture2D grunt[3]{}, turret{}, drone{};
    Texture2D bossGunship{}, bossTank{}, bossWalker{}, bossMammoth{};
    Texture2D tileGrass{}, tileDirt{}, tileMetal{}, tileCrate{}, tileConcrete{}, tileHazard{}, tilePipe{};
    Texture2D decoBarrel{}, decoSandbag{}, flag{};
    Texture2D bgSky{}, bgFar{}, bgMid{};
    Texture2D flash{}, explosion[5]{}, bullet{}, ebullet{}, missile{}, shell{}, dust{}, shockwave{}, spark{};
    Texture2D hudHp{}, hudTry{}, hudAmmo{}, cursor{}, logo{};
    Texture2D font{};

    bool Load();
    void Unload();
};
