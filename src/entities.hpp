#pragma once
#include "raylib.h"
#include <string>
#include <vector>

struct Game;
struct Art;

enum class Weapon { Pulse, Scatter, Rail };

struct Player {
    Vector2 pos{0, 0};  // feet centre
    Vector2 vel{0, 0};
    bool onGround = false, facingRight = true, dead = false, aimingUp = false;
    float coyote = 0, jumpBuf = 0, shootCd = 0, invuln = 0, anim = 0, deathT = 0;
    float slow = 0;
    float dashT = 0, dashCd = 0;
    int dashDir = 1;
    bool airDash = false;
    int weapon = 0;
    bool unlocked[3] = {true, false, false};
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

enum class BossState {
    Idle, StompWind, Stomp, Burst, Missiles, LaserWind, Laser, Dying,
    ChargeWind, Charge
};

enum class BossId {
    OldMule, Stonemason, EchoHound, Listener,
    Parrot, RoughDraft, Cinder, Skua,
    Press9, Registrar, Tailor, Bulwark,
    Ferryman, Lamplighter, QuietMile, Lancer,
    Announcer, Looper, Cantor, Choir,
    Archivist, Mapper, Okoro, Mammoth,
    HollowSquad, VoiceHorizon, Calf, FairCopy,
    Count
};

constexpr int BOSS_COUNT = (int)BossId::Count;
constexpr int ACT_COUNT = 7;
constexpr int BOSSES_PER_ACT = 4;

struct BossDef {
    BossId id = BossId::OldMule;
    const char* name = "";
    const char* texture = "";
    float maxHp = 200.0f;
    int texW = 96;
    int texH = 96;
    float spawnX = 300.0f;
    float spawnY = 224.0f;
    bool legacy = false;
    bool big = false;
};

const BossDef& GetBossDef(BossId id);
const char* BossTextureFile(BossId id);

enum class HazardKind { Foam, Fire, Slab };

struct Hazard {
    HazardKind kind = HazardKind::Foam;
    float x = 0;       // centre x
    float w = 0;
    float h = 0;
    float delay = 0;   // telegraph left before a slab lands
    float life = 0;    // active time left
    float total = 0;   // initial active time, for fading
    bool active = false;
    Color color{255, 255, 255, 255};
};

enum class PropKind { Barrel, Crate };

struct Prop {
    PropKind kind = PropKind::Barrel;
    Vector2 pos{};
    float hp = 20;
    float flash = 0;
    bool alive = true;
};

enum class PickupKind { Health, Score };

struct Pickup {
    PickupKind kind = PickupKind::Health;
    Vector2 pos{};
    float bob = 0;
    bool alive = true;
};

struct Boss {
    BossId id = BossId::OldMule;
    Vector2 pos{};
    float arenaStart = 0;
    float hp = 600, maxHp = 600, timer = 1.0f, flash = 0, anim = 0, deathT = 0, bob = 0;
    int phase = 1, maxPhase = 2, shots = 0, fired = 0, cycle = 0;
    BossState state = BossState::Idle;
    bool active = false, dying = false, dead = false, facingLeft = true, laserRight = false;

    // Extra state used by the per-boss kits.
    float sub = 0, sub2 = 0;
    float shieldT = 0;
    float stagger = 0, staggerT = 0;
    float laserOffset = 32.0f;
    float calloutT = 0;
    float baseY = 224.0f;
    float chargeDir = 1;
    int attackStep = 0;
    bool flag = false;
    Vector2 aimLag{};
    std::string callout;
    std::vector<Vector2> recorded;   // Echo Hound replay velocities
    std::vector<Vector2> ghostPos;   // queued ghost shots
    std::vector<Vector2> ghostVel;
    size_t replay = 0;
    float replayTimer = 0;

    Rectangle Hitbox() const;
    Rectangle Core() const;
    float BeamY() const;
    void Reset(BossId newId, float arena);
    void Update(float dt, Game& g);
    void Draw(const Art& a) const;
    void Say(const char* text, float time = 2.2f);
};
