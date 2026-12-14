#pragma once
#include "raylib.h"

struct Game;
struct Art;

struct Player {
    Vector2 pos{0, 0};  // feet centre
    Vector2 vel{0, 0};
    bool onGround = false, facingRight = true, dead = false, aimingUp = false;
    float coyote = 0, jumpBuf = 0, shootCd = 0, invuln = 0, anim = 0, deathT = 0;
    int hp = 6, maxHp = 6;

    Rectangle Hitbox() const;
    void Reset(Vector2 p);
    void Update(float dt, Game& g);
    void Draw(const Art& a) const;
};

enum class EnemyType { Grunt, Turret, Drone };

struct Enemy {
    EnemyType type = EnemyType::Grunt;
    Vector2 pos{}, origin{};
    float hp = 30, timer = 1.0f, anim = 0, flash = 0;
    int id = -1;
    bool alive = true, active = false, facingRight = false;

    Rectangle Hitbox() const;
    void Update(float dt, Game& g);
    void Draw(const Art& a, int act) const;
};

enum class BossState { Idle, StompWind, Stomp, Burst, Missiles, LaserWind, Laser, Dying };
enum class BossType { Gunship, Tank, Walker, Mammoth };

struct Boss {
    BossType type = BossType::Mammoth;
    Vector2 pos{};
    float arenaStart = 0;
    float hp = 600, maxHp = 600, timer = 1.0f, flash = 0, anim = 0, deathT = 0, bob = 0;
    int phase = 1, shots = 0, fired = 0, cycle = 0;
    BossState state = BossState::Idle;
    bool active = false, dying = false, dead = false, facingLeft = true, laserRight = false;

    Rectangle Hitbox() const;
    Rectangle Core() const;
    void Reset(BossType t, Vector2 p, float arena);
    void Update(float dt, Game& g);
    void Draw(const Art& a, int act) const;
};
