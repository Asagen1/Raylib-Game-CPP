#pragma once
#include "raylib.h"

struct Art {
    Texture2D playerIdle{}, playerRun[4]{}, playerJump{}, playerShoot{}, playerAimUp{};
    Texture2D grunt[5][3]{}, turret[5]{}, drone[5]{};
    Texture2D bossGunship[5]{}, bossTank[5]{}, bossWalker[5]{}, bossMammoth[5]{};
    Texture2D tileGrass{}, tileDirt{}, tileMetal{}, tileCrate{}, tileConcrete{}, tileHazard{}, tilePipe{};
    Texture2D decoBarrel{}, decoSandbag{}, flag{};
    Texture2D bgSky{}, bgFar{}, bgMid{};
    Texture2D flash{}, explosion[5]{}, bullet{}, ebullet{}, missile{}, shell{}, dust{}, shockwave{}, spark{};
    Texture2D hudHp{}, hudTry{}, hudAmmo{}, cursor{}, logo{};
    Texture2D portrait[8]{};
    Texture2D font{};

    bool Load();
    void Unload();
};
