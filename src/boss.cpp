#include "game.hpp"
#include "ui.hpp"
#include <algorithm>
#include <cmath>

static const BossDef BOSS_DEFS[BOSS_COUNT] = {
    // I - Shorefall
    {BossId::OldMule,      "OLD MULE",                "boss_old_mule",         340, 104,  84, 318, 224, false, false},
    {BossId::Stonemason,   "THE STONEMASON",          "boss_stonemason",       420, 104, 104, 285, 224, false, false},
    {BossId::EchoHound,    "ECHO HOUND",              "boss_echo_hound",       380,  88,  56, 300, 224, false, false},
    {BossId::Listener,     "THE LISTENER",            "boss_listener",         480, 144, 128, 320, 224, false, true},
    // II - The Sky Bleeds
    {BossId::Parrot,       "PARROT",                  "boss_parrot",           380, 112,  80, 285, 224, false, false},
    {BossId::RoughDraft,   "ROUGH DRAFT",             "boss_rough_draft",      420,  72,  88, 300, 224, false, false},
    {BossId::Cinder,       "FIRE MARSHAL CINDER",     "boss_cinder",           450, 116,  92, 285, 224, false, false},
    {BossId::Skua,         "SKUA",                    "boss_gunship_a2",       480, 160,  96, 300, 150, true,  true},
    // III - The Foundry
    {BossId::Press9,       "PRESS-9",                 "boss_press9",           460,  92,  96, 320, 224, false, false},
    {BossId::Registrar,    "THE REGISTRAR",           "boss_registrar",        480,  92, 102, 305, 204, false, false},
    {BossId::Tailor,       "THE TAILOR",              "boss_tailor",           520,  86, 106, 290, 224, false, false},
    {BossId::Bulwark,      "BULWARK",                 "boss_tank_a3",          640, 150,  96, 275, 224, true,  true},
    // IV - The Long March
    {BossId::Ferryman,     "THE FERRYMAN",            "boss_ferryman",         520, 116,  88, 285, 224, false, false},
    {BossId::Lamplighter,  "THE LAMPLIGHTER",         "boss_lamplighter",      540,  76, 120, 310, 224, false, false},
    {BossId::QuietMile,    "THE QUIET MILE",          "boss_quiet_mile",       580, 136,  64, 275, 224, false, false},
    {BossId::Lancer,       "LANCER",                  "boss_walker_a4",        800, 150, 130, 300, 224, true,  true},
    // V - The Choir of Rust
    {BossId::Announcer,    "THE ANNOUNCER",           "boss_announcer",        560,  96, 112, 318, 224, false, false},
    {BossId::Looper,       "THE LOOPER",              "boss_looper",           580,  92, 104, 300, 224, false, false},
    {BossId::Cantor,       "THE CANTOR",              "boss_cantor",           620, 112, 116, 310, 224, false, false},
    {BossId::Choir,        "THE CHOIR",               "boss_choir",            820, 152, 134, 310, 224, false, true},
    // VI - The Iron Mammoth
    {BossId::Archivist,    "THE ARCHIVIST",           "boss_archivist",        620,  96, 112, 305, 224, false, false},
    {BossId::Mapper,       "THE MAPPER",              "boss_mapper",           640, 104,  98, 310, 206, false, false},
    {BossId::Okoro,        "PROVOST OKORO",           "boss_okoro",            680,  92, 112, 285, 224, false, false},
    {BossId::Mammoth,      "IRON MAMMOTH",            "boss_mammoth_a5",      1000, 170, 134, 300, 224, true,  true},
    // VII - What Rises Next
    {BossId::HollowSquad,  "THE HOLLOW SQUAD",        "boss_hollow_squad",     700, 152, 120, 300, 212, false, false},
    {BossId::VoiceHorizon, "THE VOICE ON THE HORIZON","boss_voice_horizon",    720, 172, 112, 315, 214, false, false},
    {BossId::Calf,         "THE CALF",                "boss_calf",             760,  80,  72, 300, 224, false, false},
    {BossId::FairCopy,     "FAIR COPY",               "boss_fair_copy",       1000, 108, 126, 300, 224, false, true},
};

const BossDef& GetBossDef(BossId id)
{
    int i = std::clamp((int)id, 0, BOSS_COUNT - 1);
    return BOSS_DEFS[i];
}

const char* BossTextureFile(BossId id)
{
    return GetBossDef(id).texture;
}

static Vector2 AimAt(Vector2 from, Vector2 to, float speed)
{
    Vector2 d = {to.x - from.x, to.y - from.y};
    float len = sqrtf(d.x * d.x + d.y * d.y);
    if (len < 0.001f) return {0, 0};
    return {d.x / len * speed, d.y / len * speed};
}

static void FireAimed(Game& g, Vector2 from, Vector2 to, float speed, float jitter = 0, int dmg = 1, BulletKind kind = BulletKind::Enemy, float gravity = 0)
{
    Vector2 v = AimAt(from, to, speed);
    v.x += (float)GetRandomValue(-(int)jitter, (int)jitter);
    v.y += (float)GetRandomValue(-(int)jitter, (int)jitter);
    g.SpawnBullet(from, v, dmg, kind, false, gravity);
    g.SpawnBoom(from, 0.3f, true);
}

static void FireFan(Game& g, Vector2 from, Vector2 to, float speed, int count, float spread, float jitter = 0)
{
    float base = atan2f(to.y - from.y, to.x - from.x);
    for (int i = 0; i < count; i++) {
        float t = count > 1 ? (float)i - (count - 1) * 0.5f : 0.0f;
        float a = base + t * spread;
        Vector2 v = {cosf(a) * speed, sinf(a) * speed};
        v.x += (float)GetRandomValue(-(int)jitter, (int)jitter);
        v.y += (float)GetRandomValue(-(int)jitter, (int)jitter);
        g.SpawnBullet(from, v, 1, BulletKind::Enemy, false);
    }
    g.SpawnBoom(from, 0.35f, true);
}

static void FireRadial(Game& g, Vector2 from, int count, float speed, float offset = 0)
{
    for (int i = 0; i < count; i++) {
        float a = offset + (float)i * (2.0f * PI / (float)count);
        g.SpawnBullet(from, {cosf(a) * speed, sinf(a) * speed}, 1, BulletKind::Enemy, false);
    }
    g.SpawnBoom(from, 0.4f, true);
}

static void FireLob(Game& g, Vector2 from, Vector2 to, float gravity, float flight)
{
    float t = std::max(0.2f, flight);
    Vector2 v = {(to.x - from.x) / t, (to.y - from.y) / t - 0.5f * gravity * t};
    g.SpawnBullet(from, v, 1, BulletKind::Enemy, false, gravity);
}

static void FloorWave(Game& g, float x, float dir)
{
    g.SpawnBullet({x, 220}, {dir * 255.0f, 0}, 1, BulletKind::Shockwave, false);
}

static float BeamHalf(BossId id)
{
    if (id == BossId::Lancer || id == BossId::Mammoth) return 75.0f;
    return 52.0f;
}

Rectangle Boss::Hitbox() const
{
    if (GetBossDef(id).legacy) {
        switch (id) {
            case BossId::Skua: return {pos.x - 75, pos.y - 80, 150, 70};
            case BossId::Bulwark: return {pos.x - 70, pos.y - 74, 140, 74};
            case BossId::Lancer: return {pos.x - 65, pos.y - 110, 130, 110};
            default: return {pos.x - 66, pos.y - 122, 132, 120};
        }
    }
    const BossDef& d = GetBossDef(id);
    return {pos.x - d.texW * 0.5f + 4.0f, pos.y - d.texH + 2.0f, (float)d.texW - 8.0f, (float)d.texH - 4.0f};
}

Rectangle Boss::Core() const
{
    if (GetBossDef(id).legacy) {
        switch (id) {
            case BossId::Skua: return {pos.x - 30, pos.y - 68, 55, 36};
            case BossId::Bulwark: return {pos.x - 28, pos.y - 62, 50, 38};
            case BossId::Lancer: return {pos.x - 30, pos.y - 88, 50, 48};
            default: return {pos.x - 40, pos.y - 104, 54, 50};
        }
    }
    const BossDef& d = GetBossDef(id);
    float w = d.texW * 0.36f;
    float h = d.texH * 0.38f;
    return {pos.x - w * 0.5f, pos.y - d.texH * 0.55f - h * 0.5f, w, h};
}

float Boss::BeamY() const
{
    return pos.y - laserOffset;
}

void Boss::Say(const char* text, float time)
{
    callout = text ? text : "";
    calloutT = time;
}

void Boss::Reset(BossId newId, float arena)
{
    const BossDef& d = GetBossDef(newId);
    id = newId;
    arenaStart = arena;
    maxHp = d.maxHp;
    hp = maxHp;
    maxPhase = d.big ? 3 : 2;
    pos = {arena + d.spawnX, d.spawnY};
    baseY = d.spawnY;
    phase = 1;
    state = BossState::Idle;
    timer = 1.25f;
    flash = 0;
    anim = 0;
    deathT = 0;
    bob = 0;
    shots = 0;
    fired = 0;
    cycle = 0;
    active = true;
    dying = false;
    dead = false;
    facingLeft = true;
    laserRight = false;
    sub = sub2 = 0;
    shieldT = 0;
    stagger = 0;
    staggerT = 0;
    calloutT = 0;
    callout.clear();
    recorded.clear();
    ghostPos.clear();
    ghostVel.clear();
    replay = 0;
    replayTimer = 0;
    attackStep = 0;
    flag = false;
    aimLag = {pos.x - 100, pos.y};
    chargeDir = -1;
    laserOffset = 32.0f;
    if (newId == BossId::Mapper) laserOffset = 16.0f;
    if (newId == BossId::VoiceHorizon) laserOffset = 24.0f;
    if (newId == BossId::Choir) laserOffset = 34.0f;
    if (newId == BossId::Lancer) laserOffset = 34.0f;
    if (newId == BossId::Mammoth) laserOffset = 32.0f;
}

static void UpdateLaserState(Boss& b, float dt, Game& g)
{
    if (b.state == BossState::LaserWind) {
        if (b.timer <= 0) {
            b.state = BossState::Laser;
            b.timer = 0.72f;
            g.shake = std::fmax(g.shake, 4.0f);
            g.audio.Play(g.audio.laser, 0.9f, 0.7f);
        }
    } else if (b.state == BossState::Laser) {
        float beamY = b.BeamY();
        float half = BeamHalf(b.id);
        float x0 = b.laserRight ? b.pos.x + half : b.arenaStart;
        float x1 = b.laserRight ? b.arenaStart + VW : b.pos.x - half;
        Rectangle beam = {std::min(x0, x1), beamY, fabsf(x1 - x0), 6};
        if (!g.player.dead && g.player.invuln <= 0 &&
            CheckCollisionRecs(beam, g.player.Hitbox())) {
            g.DamagePlayer(1);
        }
        if (b.timer <= 0) {
            b.state = BossState::Idle;
            b.timer = 1.8f;
        }
    }
}

static void QueueGhostShots(Boss& b, Game& g, float maxAge, int maxCount)
{
    b.ghostPos.clear();
    b.ghostVel.clear();
    b.replay = 0;
    b.replayTimer = 0.15f;
    std::vector<const ShotRecord*> picks;
    for (const auto& s : g.shotHistory) {
        if (s.age <= maxAge) picks.push_back(&s);
    }
    int start = std::max(0, (int)picks.size() - maxCount);
    for (int i = start; i < (int)picks.size(); i++) {
        b.ghostPos.push_back(picks[i]->pos);
        b.ghostVel.push_back(picks[i]->vel);
    }
}

static void EmitGhosts(Boss& b, float dt, Game& g)
{
    if (b.replay >= b.ghostVel.size()) return;
    b.replayTimer -= dt;
    while (b.replayTimer <= 0 && b.replay < b.ghostVel.size()) {
        Vector2 p = b.ghostPos[b.replay];
        Vector2 v = b.ghostVel[b.replay];
        g.SpawnBullet(p, {v.x * 0.82f, v.y * 0.82f}, 1, BulletKind::Enemy, false);
        g.SpawnBoom(p, 0.3f, true);
        b.replay++;
        b.replayTimer += 0.12f;
    }
    if (b.replay >= b.ghostVel.size()) {
        b.ghostPos.clear();
        b.ghostVel.clear();
        b.replay = 0;
    }
}

static float ClampBossX(const Boss& b, float x, float margin = 52.0f)
{
    return std::clamp(x, b.arenaStart + margin, b.arenaStart + VW - margin);
}

static void MoveGroundToward(Boss& b, float dt, Game& g, float speed, float stopDist = 120.0f, float margin = 52.0f)
{
    float dx = g.player.pos.x - b.pos.x;
    if (fabsf(dx) > stopDist) {
        float dir = dx > 0 ? 1.0f : -1.0f;
        b.pos.x = ClampBossX(b, b.pos.x + dir * speed * dt, margin);
    }
}

static void HopUpdate(Boss& b, float dt, float gravity = 700.0f)
{
    if (b.bob > 0 || b.sub2 > 0) {
        b.bob += b.sub2 * dt;
        b.sub2 -= gravity * dt;
        if (b.bob <= 0) {
            b.bob = 0;
            b.sub2 = 0;
        }
    }
    b.pos.y = b.baseY - b.bob;
}

void Boss::Update(float dt, Game& g)
{
    if (!active || dead) return;
    anim += dt;
    if (flash > 0) flash -= dt;
    if (shieldT > 0) shieldT -= dt;
    if (calloutT > 0) calloutT -= dt;

    if (dying) {
        deathT -= dt;
        if (GetRandomValue(0, 2) == 0) {
            const BossDef& dd = GetBossDef(id);
            g.SpawnBoom({pos.x + (float)GetRandomValue(-dd.texW / 2, dd.texW / 2),
                         pos.y - (float)GetRandomValue(10, dd.texH)},
                        0.8f + GetRandomValue(0, 40) / 100.0f);
        }
        g.shake = fmaxf(g.shake, 4.0f);
        if (deathT <= 0) {
            dead = true;
            active = false;
            dying = false;
            state = BossState::Idle;
            g.OnBossDefeated();
        }
        return;
    }

    float frac = hp / maxHp;
    int ph = 1;
    if (maxPhase == 2) ph = frac > 0.5f ? 1 : 2;
    else ph = frac > 0.66f ? 1 : (frac > 0.33f ? 2 : 3);
    if (ph > phase) {
        phase = ph;
        flash = 0.45f;
        g.shake = 8;
        g.audio.Play(g.audio.stomp, 0.75f, 0.9f);
        g.SpawnBurst({pos.x, pos.y - 60}, {255, 190, 90, 255}, 22, 200, 260);
        if (g.OnBossPhase(phase)) return;
    }

    float dx = g.player.pos.x - pos.x;
    facingLeft = dx < 0;
    aimLag.x += (g.player.pos.x - aimLag.x) * std::min(1.0f, dt * 1.2f);
    aimLag.y += (g.player.pos.y - aimLag.y) * std::min(1.0f, dt * 1.2f);

    if (staggerT > 0) {
        staggerT -= dt;
        if (staggerT <= 0) {
            staggerT = 0;
            state = BossState::Idle;
            timer = 1.0f;
        }
        return;
    }
    if (stagger > 0) stagger = std::fmax(0.0f, stagger - 10.0f * dt);

    // Existing four Guardians keep their original behaviour.
    switch (id) {
        case BossId::Skua:
        case BossId::Bulwark:
        case BossId::Lancer:
        case BossId::Mammoth: {
            if (id == BossId::Skua) {
                pos.x = arenaStart + 300.0f + sinf(anim * 0.7f) * 55.0f;
                pos.y = 150.0f + sinf(anim * 1.5f) * 12.0f;
            } else if (fabsf(dx) > 120.0f) {
                float speed = id == BossId::Bulwark ? 28.0f
                            : id == BossId::Lancer ? 20.0f
                            : 16.0f + phase * 6.0f;
                float dir = dx < 0 ? -1.0f : 1.0f;
                float nx = pos.x + dir * speed * dt;
                pos.x = std::clamp(nx, arenaStart + 180.0f, arenaStart + VW - 110.0f);
            }
            if (shieldT > 0) {} // legacy bosses do not use shields
            timer -= dt;
            switch (state) {
                case BossState::Idle:
                    if (timer <= 0) {
                        fired = 0;
                        if (id == BossId::Skua) {
                            state = (cycle++ % 3 == 2) ? BossState::Missiles : BossState::Burst;
                            timer = 0.0f;
                        } else if (id == BossId::Bulwark) {
                            int pick = cycle++ % 3;
                            state = pick == 0 ? BossState::Burst
                                  : pick == 1 ? BossState::Missiles : BossState::StompWind;
                            timer = pick == 2 ? 0.5f : 0.0f;
                        } else if (id == BossId::Lancer) {
                            int pick = cycle++ % 3;
                            if (pick == 0) laserRight = g.player.pos.x > pos.x;
                            state = pick == 0 ? BossState::LaserWind
                                  : pick == 1 ? BossState::Missiles : BossState::Burst;
                            timer = pick == 0 ? 0.9f : 0.0f;
                        } else {
                            int pick = cycle++ % 4;
                            if (pick == 3) laserRight = g.player.pos.x > pos.x;
                            state = pick == 0 ? BossState::StompWind
                                  : pick == 1 ? BossState::Burst
                                  : pick == 2 ? BossState::Missiles : BossState::LaserWind;
                            timer = pick == 0 ? 0.55f : (pick == 3 ? 0.9f : 0.0f);
                        }
                    }
                    break;
                case BossState::StompWind:
                    if (timer <= 0) {
                        state = BossState::Stomp;
                        timer = 0.28f;
                        g.shake = 8;
                        g.audio.Play(g.audio.stomp, 0.95f, 0.9f);
                        bool right = g.player.pos.x > pos.x;
                        float dir = right ? 1.0f : -1.0f;
                        g.SpawnBullet({pos.x + dir * 70, 220}, {dir * 255, 0}, 1,
                                      BulletKind::Shockwave, false);
                        g.SpawnBurst({pos.x + dir * 60, 222}, {230, 200, 150, 255}, 14, 140, 240);
                    }
                    break;
                case BossState::Stomp:
                    if (timer <= 0) {
                        state = BossState::Idle;
                        timer = 1.6f - phase * 0.18f;
                    }
                    break;
                case BossState::Burst:
                    if (fired < ((id == BossId::Skua && phase >= 3) ? 5 : 3)) {
                        if (timer <= 0) {
                            Vector2 from;
                            if (id == BossId::Skua) from = {pos.x - 30, pos.y - 30};
                            else if (id == BossId::Bulwark) from = {pos.x - 55, pos.y - 45};
                            else if (id == BossId::Lancer) from = {pos.x - 55, pos.y - 70};
                            else from = {pos.x - 78, pos.y - 74};
                            Vector2 to = {g.player.pos.x, g.player.pos.y - 20};
                            Vector2 v = AimAt(from, to, id == BossId::Skua ? 270.0f : 250.0f);
                            v.x += (float)GetRandomValue(-18, 18);
                            v.y += (float)GetRandomValue(-18, 18);
                            g.SpawnBullet(from, v, 1, BulletKind::Enemy, false);
                            g.SpawnBoom(from, 0.35f, true);
                            g.audio.Play(g.audio.enemyShoot, 0.8f, 0.4f);
                            fired++;
                            timer = 0.16f;
                        }
                    } else {
                        state = BossState::Idle;
                        timer = 1.35f;
                    }
                    break;
                case BossState::Missiles:
                    if (fired < 3) {
                        if (timer <= 0) {
                            Vector2 from, vel;
                            if (id == BossId::Skua) {
                                from = {pos.x - 20, pos.y - 35};
                                vel = {-40.0f, -200.0f};
                            } else if (id == BossId::Bulwark) {
                                from = {pos.x - 62, pos.y - 52};
                                vel = {-90.0f, -210.0f};
                            } else if (id == BossId::Lancer) {
                                from = {pos.x - 16, pos.y - 70};
                                vel = {-55.0f, -230.0f};
                            } else {
                                from = {pos.x - 16, pos.y - 104};
                                vel = {-55.0f, -235.0f};
                            }
                            vel.x += GetRandomValue(-15, 15);
                            g.SpawnBullet(from, vel, 1, BulletKind::Missile, false, 175.0f);
                            g.audio.Play(g.audio.missile, 1.0f, 0.5f);
                            fired++;
                            timer = 0.24f;
                        }
                    } else {
                        state = BossState::Idle;
                        timer = 1.6f;
                    }
                    break;
                case BossState::LaserWind:
                    if (timer <= 0) {
                        state = BossState::Laser;
                        timer = 0.72f;
                        g.shake = 4;
                        g.audio.Play(g.audio.laser, 0.9f, 0.7f);
                    }
                    break;
                case BossState::Laser: {
                    float beamY = BeamY();
                    float half = BeamHalf(id);
                    float x0 = laserRight ? pos.x + half : arenaStart;
                    float x1 = laserRight ? arenaStart + VW : pos.x - half;
                    Rectangle beam = {std::min(x0, x1), beamY, fabsf(x1 - x0), 6};
                    if (!g.player.dead && g.player.invuln <= 0 &&
                        CheckCollisionRecs(beam, g.player.Hitbox())) {
                        g.DamagePlayer(1);
                    }
                    if (timer <= 0) {
                        state = BossState::Idle;
                        timer = 2.0f;
                    }
                    break;
                }
                default: break;
            }
            return;
        }
        default: break;
    }

    // New bosses share laser handling and ghost-shot emission.
    if (state == BossState::LaserWind || state == BossState::Laser) {
        UpdateLaserState(*this, dt, g);
        return;
    }
    EmitGhosts(*this, dt, g);

    switch (id) {
        case BossId::OldMule: {
            pos.x = arenaStart + 318.0f;
            if (state == BossState::Idle) {
                timer -= dt;
                if (timer <= 0) {
                    state = BossState::Burst;
                    fired = 0;
                    timer = 0;
                    cycle++;
                }
            } else if (state == BossState::Burst) {
                if (timer <= 0) {
                    int maxShots = phase >= 2 ? 4 : 2;
                    if (fired < maxShots) {
                        Vector2 from = {pos.x - 34, pos.y - 46};
                        Vector2 aim = aimLag;
                        if (phase >= 2 && (fired % 2) == 1) {
                            aim = {g.player.pos.x + g.player.vel.x * 0.25f, g.player.pos.y - 20};
                        }
                        Vector2 to = {aim.x, aim.y - 20};
                        FireAimed(g, from, to, 225, 2, 1);
                        if (phase >= 2) {
                            FireFan(g, {pos.x, pos.y - 68}, {g.player.pos.x, g.player.pos.y - 20}, 190, 3, 0.24f);
                        }
                        g.audio.Play(g.audio.enemyShoot, 0.72f, 0.42f);
                        g.SpawnBoom(from, 0.4f, true);
                        fired++;
                        timer = 0.22f;
                    } else {
                        state = BossState::Idle;
                        timer = 1.45f - phase * 0.15f;
                    }
                }
            }
            break;
        }
        case BossId::Stonemason: {
            MoveGroundToward(*this, dt, g, 18.0f + phase * 4.0f, 130.0f);
            timer -= dt;
            if (timer <= 0) {
                int pick = cycle++ % 3;
                if (pick == 0) {
                    int n = phase >= 2 ? 4 : 2;
                    for (int i = 0; i < n; i++) {
                        float xx = g.player.pos.x + (i == 0 ? 0.0f : (i % 2 ? 64.0f : -64.0f) * ((i + 1) / 2));
                        g.AddSlab(xx, 28.0f, 0.75f);
                    }
                    g.audio.Play(g.audio.stomp, 0.85f, 0.55f);
                    timer = 1.15f;
                } else if (pick == 1) {
                    FireFan(g, {pos.x - 38, pos.y - 58}, {g.player.pos.x, g.player.pos.y - 20}, 215,
                            5 + phase, 0.18f);
                    timer = 1.2f;
                } else {
                    float dir = dx > 0 ? 1.0f : -1.0f;
                    FloorWave(g, pos.x + dir * 55.0f, dir);
                    g.audio.Play(g.audio.stomp, 0.9f, 0.6f);
                    timer = 1.25f;
                }
            }
            break;
        }
        case BossId::EchoHound: {
            float speed = 85.0f + phase * 22.0f;
            if (fabsf(dx) > 155.0f) pos.x += (dx > 0 ? 1.0f : -1.0f) * speed * dt;
            else if (fabsf(dx) < 85.0f) pos.x -= (dx > 0 ? 1.0f : -1.0f) * speed * 0.8f * dt;
            pos.x = ClampBossX(*this, pos.x, 58.0f);
            sub -= dt;
            if (sub <= 0 && bob <= 0) {
                sub = phase >= 2 ? 1.0f : 1.4f;
                sub2 = 255.0f;
                bob = 0.01f;
            }
            HopUpdate(*this, dt);
            // Replay recorded player shots one second later from the mouth.
            if (replay < recorded.size()) {
                replayTimer -= dt;
                if (replayTimer <= 0) {
                    Vector2 v = recorded[replay];
                    float dirTo = dx < 0 ? -1.0f : 1.0f;
                    Vector2 out = {v.x == 0 ? dirTo * 380.0f : -v.x * 0.72f, v.y * 0.72f};
                    Vector2 mouth = {pos.x + (facingLeft ? -22.0f : 22.0f), pos.y - 24.0f};
                    g.SpawnBullet(mouth, out, 1, BulletKind::Enemy, false);
                    g.SpawnBoom(mouth, 0.35f, true);
                    g.audio.Play(g.audio.enemyShoot, 1.2f, 0.35f);
                    replay++;
                    replayTimer = 0.11f;
                }
            } else if (!recorded.empty()) {
                recorded.clear();
                replay = 0;
            }
            timer -= dt;
            if (timer <= 0) {
                Vector2 from = {pos.x + (facingLeft ? -22.0f : 22.0f), pos.y - 24.0f};
                FireAimed(g, from, {g.player.pos.x, g.player.pos.y - 20}, 255, 4);
                g.audio.Play(g.audio.enemyShoot, 1.15f, 0.35f);
                timer = 1.35f - phase * 0.22f;
            }
            break;
        }
        case BossId::Listener: {
            pos.x = arenaStart + 320.0f;
            if (state == BossState::Idle) {
                timer -= dt;
                if (timer <= 0) {
                    int pick = cycle++ % (phase == 1 ? 2 : 3);
                    if (phase == 1) {
                        if (pick == 0) {
                            QueueGhostShots(*this, g, 9.8f, 8);
                            FireRadial(g, {pos.x, pos.y - 80}, 5, 96, anim);
                        } else {
                            FireFan(g, {pos.x - 10, pos.y - 80}, {g.player.pos.x, g.player.pos.y - 20}, 185,
                                    5, 0.2f);
                        }
                        timer = 1.65f;
                    } else {
                        if (pick == 0 || (phase == 3 && pick == 2)) {
                            laserRight = g.player.pos.x > pos.x;
                            state = BossState::LaserWind;
                            timer = 0.75f;
                            g.audio.Play(g.audio.stomp, 0.85f, 0.55f);
                        } else if (pick == 1) {
                            for (int k = -1; k <= 1; k++) {
                                Vector2 from = {pos.x + k * 28.0f, pos.y - 92};
                                FireLob(g, from, {g.player.pos.x + k * 30.0f, g.player.pos.y - 12},
                                        260.0f, 0.85f + 0.1f * phase);
                            }
                            FireFan(g, {pos.x, pos.y - 78}, {g.player.pos.x, g.player.pos.y - 20}, 190, 4, 0.22f);
                            timer = 1.45f - 0.12f * phase;
                        } else {
                            FireRadial(g, {pos.x, pos.y - 82}, 8, 125, anim);
                            timer = 1.35f;
                        }
                    }
                }
            }
            break;
        }
        case BossId::Parrot: {
            float speed = 36.0f + phase * 16.0f;
            pos.x += chargeDir * speed * dt;
            if (pos.x < arenaStart + 65.0f) { pos.x = arenaStart + 65.0f; chargeDir = 1; }
            if (pos.x > arenaStart + VW - 65.0f) { pos.x = arenaStart + VW - 65.0f; chargeDir = -1; }
            if (sub2 > 0) {
                sub2 -= dt;
                if (sub2 <= 0) {
                    Vector2 from = {pos.x, pos.y - 52};
                    FireFan(g, from, {g.player.pos.x, g.player.pos.y - 20}, 235,
                            3 + phase, 0.17f);
                    g.audio.Play(g.audio.enemyShoot, 0.78f, 0.5f);
                    if (phase >= 2 && !flag) {
                        flag = true;
                        sub2 = 0.24f;
                    } else {
                        flag = false;
                    }
                }
            } else {
                timer -= dt;
                if (timer <= 0) {
                    static const char* spoofs[4] = {"LEFT!", "DUCK!", "CLEAR TO LAND!", "HOLD FIRE!"};
                    Say(spoofs[cycle % 4], 1.25f);
                    cycle++;
                    sub2 = 0.55f;
                    timer = 1.95f - 0.25f * phase;
                }
            }
            break;
        }
        case BossId::RoughDraft: {
            MoveGroundToward(*this, dt, g, 22.0f + phase * 8.0f, 75.0f);
            sub -= dt;
            if (sub <= 0 && bob <= 0) {
                sub = 1.3f;
                sub2 = 250.0f;
                bob = 0.01f;
            }
            HopUpdate(*this, dt);
            if (attackStep > 0) {
                timer -= dt;
                if (timer <= 0) {
                    Vector2 from = {pos.x + (facingLeft ? -18.0f : 18.0f), pos.y - 42.0f};
                    FireAimed(g, from, {g.player.pos.x, g.player.pos.y - 20}, 225, 5);
                    g.audio.Play(g.audio.enemyShoot, 1.05f, 0.4f);
                    attackStep--;
                    timer = 0.17f;
                }
            } else {
                timer -= dt;
                if (timer <= 0) {
                    attackStep = 2 + phase;
                    timer = 0.0f;
                    if (cycle % 3 == 0) Say("ROOK. ROOK. ROOK.", 1.5f);
                    cycle++;
                }
            }
            break;
        }
        case BossId::Cinder: {
            MoveGroundToward(*this, dt, g, 15.0f + phase * 5.0f, 130.0f);
            timer -= dt;
            if (timer <= 0) {
                int pick = cycle++ % 3;
                if (pick == 0) {
                    g.AddFoam(std::clamp(g.player.pos.x, arenaStart + 60.0f, arenaStart + VW - 60.0f), 110.0f, 4.5f);
                    g.AddFoam(ClampBossX(*this, pos.x), 120.0f, 4.5f);
                    Say("PLEASE STAND STILL. THIS IS FOR YOUR SAFETY.", 2.2f);
                    timer = 1.6f;
                } else if (pick == 1) {
                    int n = phase >= 2 ? 4 : 3;
                    for (int i = 0; i < n; i++) {
                        float xx = i == 0 ? g.player.pos.x
                                 : i == 1 ? pos.x - 70.0f
                                 : i == 2 ? pos.x + 70.0f
                                 : g.player.pos.x + 48.0f;
                        g.AddFire(std::clamp(xx, arenaStart + 28.0f, arenaStart + VW - 28.0f), 32.0f, 2.4f);
                    }
                    timer = 1.75f;
                } else {
                    FireFan(g, {pos.x, pos.y - 48}, {g.player.pos.x, g.player.pos.y - 20}, 210, 3 + phase, 0.2f);
                    timer = 1.35f;
                }
            }
            break;
        }
        case BossId::Press9: {
            pos.x = arenaStart + 320.0f;
            timer -= dt;
            if (timer <= 0) {
                int pick = cycle++ % 3;
                if (pick == 0) {
                    int n = phase >= 2 ? 3 : 2;
                    for (int i = 0; i < n; i++) {
                        float xx = g.player.pos.x + (i == 0 ? 0.0f : (i == 1 ? 56.0f : -56.0f));
                        g.AddSlab(std::clamp(xx, arenaStart + 28.0f, arenaStart + VW - 28.0f), 34.0f, 0.7f);
                    }
                    g.audio.Play(g.audio.stomp, 0.9f, 0.6f);
                    timer = 1.35f;
                } else if (pick == 1) {
                    FireFan(g, {pos.x - 10, pos.y - 66}, {g.player.pos.x, g.player.pos.y - 20}, 205,
                            5 + phase, 0.17f);
                    timer = 1.2f;
                } else {
                    FireRadial(g, {pos.x, pos.y - 58}, 6 + phase, 112, anim);
                    timer = 1.45f;
                }
            }
            break;
        }
        case BossId::Registrar: {
            pos.y = baseY + sinf(anim * 2.1f) * 5.0f;
            MoveGroundToward(*this, dt, g, 24.0f, 150.0f, 62.0f);
            if (phase >= 2 && shieldT <= 0 && cycle % 5 == 4) shieldT = 1.8f;
            timer -= dt;
            if (timer <= 0) {
                int pick = cycle++ % 3;
                if (pick == 0) {
                    FireFan(g, {pos.x, pos.y - 60}, {g.player.pos.x, g.player.pos.y - 20}, 210,
                            6 + (phase >= 2 ? 2 : 0), 0.15f);
                    timer = 1.35f;
                } else if (pick == 1) {
                    g.AddSlab(g.player.pos.x, 30.0f, 0.85f);
                    g.AddSlab(g.player.pos.x + 70.0f, 24.0f, 1.0f);
                    if (phase >= 2) g.AddSlab(g.player.pos.x - 70.0f, 24.0f, 1.0f);
                    timer = 1.55f;
                } else {
                    FireRadial(g, {pos.x, pos.y - 56}, 6 + phase * 2, 108, anim);
                    timer = 1.4f;
                }
            }
            break;
        }
        case BossId::Tailor: {
            if (state == BossState::Idle) {
                MoveGroundToward(*this, dt, g, 32.0f, 90.0f);
                timer -= dt;
                if (timer <= 0) {
                    int pick = cycle % 2;
                    if (pick == 0) {
                        chargeDir = dx > 0 ? 1.0f : -1.0f;
                        state = BossState::ChargeWind;
                        timer = 0.5f;
                        Say("HOLD STILL. I'LL TAKE IT IN.", 1.4f);
                    } else {
                        FireFan(g, {pos.x + (facingLeft ? -24.0f : 24.0f), pos.y - 48},
                                {g.player.pos.x, g.player.pos.y - 20}, 260, 5 + phase, 0.16f);
                        g.audio.Play(g.audio.enemyShoot, 1.0f, 0.4f);
                        cycle++;
                        timer = 1.15f;
                    }
                }
            } else if (state == BossState::ChargeWind) {
                timer -= dt;
                if (timer <= 0) {
                    state = BossState::Charge;
                    timer = 0.45f + (phase >= 2 ? 0.12f : 0.0f);
                }
            } else if (state == BossState::Charge) {
                pos.x = ClampBossX(*this, pos.x + chargeDir * (300.0f + phase * 30.0f) * dt, 50.0f);
                sub -= dt;
                if (sub <= 0) { sub = 0.05f; g.SpawnBurst({pos.x, pos.y - 20}, {230, 200, 150, 255}, 2, 60, 120); }
                timer -= dt;
                if (timer <= 0 || pos.x <= arenaStart + 50.5f || pos.x >= arenaStart + VW - 50.5f) {
                    state = BossState::Idle;
                    timer = 1.0f;
                    cycle++;
                }
            }
            break;
        }
        case BossId::Ferryman: {
            pos.x += chargeDir * (26.0f + phase * 8.0f) * dt;
            if (pos.x < arenaStart + 68.0f) { pos.x = arenaStart + 68.0f; chargeDir = 1; }
            if (pos.x > arenaStart + VW - 68.0f) { pos.x = arenaStart + VW - 68.0f; chargeDir = -1; }
            timer -= dt;
            if (timer <= 0) {
                int pick = cycle++ % 3;
                if (pick == 0) {
                    int n = phase >= 2 ? 3 : 2;
                    for (int i = 0; i < n; i++) {
                        FireLob(g, {pos.x + (i - (n - 1) * 0.5f) * 24.0f, pos.y - 54},
                                {g.player.pos.x + (i - (n - 1) * 0.5f) * 34.0f, g.player.pos.y - 10},
                                220.0f, 0.8f + i * 0.1f);
                    }
                    timer = 1.45f;
                } else if (pick == 1) {
                    FloorWave(g, pos.x - 52.0f, -1.0f);
                    FloorWave(g, pos.x + 52.0f, 1.0f);
                    g.audio.Play(g.audio.stomp, 0.85f, 0.6f);
                    timer = 1.5f;
                } else {
                    FireFan(g, {pos.x, pos.y - 48}, {g.player.pos.x, g.player.pos.y - 20}, 200, 5, 0.2f);
                    timer = 1.25f;
                }
            }
            break;
        }
        case BossId::Lamplighter: {
            MoveGroundToward(*this, dt, g, 18.0f + phase * 4.0f, 190.0f);
            timer -= dt;
            if (timer <= 0) {
                int pick = cycle++ % 3;
                if (pick == 0) {
                    laserRight = g.player.pos.x > pos.x;
                    state = BossState::LaserWind;
                    timer = 0.72f;
                    g.audio.Play(g.audio.stomp, 0.85f, 0.55f);
                } else if (pick == 1) {
                    FireRadial(g, {pos.x, pos.y - 86}, 7 + phase, 112, anim);
                    timer = 1.35f;
                } else {
                    FireFan(g, {pos.x, pos.y - 88}, {g.player.pos.x, g.player.pos.y - 20}, 205,
                            4 + phase, 0.19f);
                    timer = 1.2f;
                }
            }
            break;
        }
        case BossId::QuietMile: {
            if (state == BossState::Idle) {
                MoveGroundToward(*this, dt, g, 26.0f, 150.0f, 72.0f);
                timer -= dt;
                if (timer <= 0) {
                    if (cycle % 2 == 0) {
                        chargeDir = dx > 0 ? 1.0f : -1.0f;
                        state = BossState::ChargeWind;
                        timer = 0.55f;
                        g.shake = 4;
                    } else {
                        g.AddSlab(g.player.pos.x, 32.0f, 0.65f);
                        if (phase >= 2) g.AddSlab(g.player.pos.x + 64.0f, 28.0f, 0.8f);
                        float dir = dx > 0 ? 1.0f : -1.0f;
                        FloorWave(g, pos.x + dir * 68.0f, dir);
                        cycle++;
                        timer = 1.25f;
                    }
                }
            } else if (state == BossState::ChargeWind) {
                timer -= dt;
                if (timer <= 0) {
                    state = BossState::Charge;
                    timer = 1.15f + (phase >= 2 ? 0.3f : 0.0f);
                }
            } else if (state == BossState::Charge) {
                pos.x = ClampBossX(*this, pos.x + chargeDir * (230.0f + phase * 30.0f) * dt, 66.0f);
                sub -= dt;
                if (sub <= 0) { sub = 0.05f; g.SpawnBurst({pos.x, pos.y - 10}, {220, 200, 170, 255}, 2, 50, 100); }
                timer -= dt;
                if (timer <= 0 || pos.x <= arenaStart + 66.5f || pos.x >= arenaStart + VW - 66.5f) {
                    state = BossState::Idle;
                    timer = 1.0f;
                    cycle++;
                }
            }
            break;
        }
        case BossId::Announcer: {
            pos.x = arenaStart + 318.0f;
            timer -= dt;
            if (timer <= 0) {
                int pick = cycle++ % 3;
                if (pick == 0) {
                    FireRadial(g, {pos.x, pos.y - 78}, 8 + (phase >= 2 ? 2 : 0), 118, anim);
                    Say("ATTENTION.", 1.0f);
                    timer = 1.35f;
                } else if (pick == 1) {
                    FloorWave(g, pos.x - 30.0f, -1.0f);
                    FloorWave(g, pos.x + 30.0f, 1.0f);
                    g.audio.Play(g.audio.stomp, 0.9f, 0.6f);
                    timer = 1.5f;
                } else {
                    FireFan(g, {pos.x - 14, pos.y - 82}, {g.player.pos.x, g.player.pos.y - 20}, 210,
                            5 + phase, 0.2f);
                    timer = 1.2f;
                }
            }
            break;
        }
        case BossId::Looper: {
            MoveGroundToward(*this, dt, g, 20.0f, 140.0f);
            timer -= dt;
            if (timer <= 0) {
                int pick = cycle++ % 3;
                if (pick == 0) {
                    FireFan(g, {pos.x - 16, pos.y - 54}, {g.player.pos.x, g.player.pos.y - 20}, 215,
                            5 + (phase >= 2 ? 2 : 0), 0.17f);
                    timer = 1.25f;
                } else if (pick == 1) {
                    FireRadial(g, {pos.x, pos.y - 56}, 6 + phase * 2, 112, anim);
                    timer = 1.35f;
                } else {
                    for (int i = 0; i < 3; i++)
                        FireLob(g, {pos.x, pos.y - 60}, {g.player.pos.x + (i - 1) * 36.0f, g.player.pos.y - 10},
                                220.0f, 0.78f + i * 0.08f);
                    timer = 1.4f;
                }
                if (cycle % 4 == 3) {
                    pos.x = arenaStart + (pos.x < arenaStart + VW * 0.5f ? 360.0f : 120.0f);
                    g.SpawnBurst({pos.x, pos.y - 40}, {200, 180, 255, 255}, 14, 150, 100);
                    g.SpawnBoom({pos.x, pos.y - 40}, 0.6f);
                }
            }
            break;
        }
        case BossId::Cantor: {
            pos.x = arenaStart + 310.0f;
            if (shots > 0) {
                sub -= dt;
                if (sub <= 0) {
                    FireFan(g, {pos.x, pos.y - 86}, {g.player.pos.x, g.player.pos.y - 20}, 210, 3, 0.2f);
                    g.audio.Play(g.audio.enemyShoot, 0.85f + shots * 0.05f, 0.4f);
                    shots--;
                    sub = 0.26f;
                    if (shots == 0) timer = 1.25f;
                }
            } else {
                timer -= dt;
                if (timer <= 0) {
                    int pick = cycle++ % 3;
                    if (pick == 0) {
                        shots = 3 + (phase >= 2 ? 1 : 0);
                        sub = 0.0f;
                    } else if (pick == 1) {
                        FireRadial(g, {pos.x, pos.y - 78}, 8 + phase * 2, 122, anim);
                        timer = 1.3f;
                    } else {
                        FloorWave(g, pos.x - 40.0f, -1.0f);
                        FloorWave(g, pos.x + 40.0f, 1.0f);
                        g.AddSlab(g.player.pos.x, 30.0f, 0.75f);
                        timer = 1.35f;
                    }
                }
            }
            break;
        }
        case BossId::Choir: {
            MoveGroundToward(*this, dt, g, 12.0f, 150.0f);
            timer -= dt;
            if (timer <= 0) {
                int pick = cycle++ % 4;
                if (phase >= 2 && pick == 0) {
                    laserRight = g.player.pos.x > pos.x;
                    state = BossState::LaserWind;
                    timer = 0.78f;
                    g.audio.Play(g.audio.stomp, 0.8f, 0.6f);
                } else if (pick == 1) {
                    FireRadial(g, {pos.x, pos.y - 88}, 10 + phase * 2, 128, anim);
                    FireFan(g, {pos.x, pos.y - 80}, {g.player.pos.x, g.player.pos.y - 20}, 205, 3, 0.2f);
                    timer = 1.4f - 0.1f * phase;
                } else if (pick == 2) {
                    FloorWave(g, pos.x - 40.0f, -1.0f);
                    FloorWave(g, pos.x + 40.0f, 1.0f);
                    FireRadial(g, {pos.x, pos.y - 80}, 6, 170, anim + 0.3f);
                    g.audio.Play(g.audio.stomp, 0.9f, 0.65f);
                    timer = 1.35f;
                } else {
                    FireFan(g, {pos.x, pos.y - 86}, {g.player.pos.x, g.player.pos.y - 20}, 215,
                            5 + phase * 2, 0.16f);
                    if (phase >= 3) QueueGhostShots(*this, g, 9.5f, 4);
                    timer = 1.25f - 0.08f * phase;
                }
            }
            break;
        }
        case BossId::Archivist: {
            MoveGroundToward(*this, dt, g, 18.0f, 150.0f);
            timer -= dt;
            if (timer <= 0) {
                int pick = cycle++ % 3;
                if (pick == 0) {
                    QueueGhostShots(*this, g, 9.5f, 6);
                    FireRadial(g, {pos.x, pos.y - 76}, 6, 105, anim);
                    timer = 1.65f;
                } else if (pick == 1) {
                    FireFan(g, {pos.x, pos.y - 72}, {g.player.pos.x, g.player.pos.y - 20}, 215,
                            6 + phase, 0.15f);
                    timer = 1.3f;
                } else {
                    for (int i = 0; i < 3; i++)
                        FireLob(g, {pos.x, pos.y - 78}, {g.player.pos.x + (i - 1) * 34.0f, g.player.pos.y - 10},
                                230.0f, 0.78f + i * 0.07f);
                    timer = 1.35f;
                }
            }
            break;
        }
        case BossId::Mapper: {
            pos.y = baseY + sinf(anim * 2.2f) * 5.0f;
            MoveGroundToward(*this, dt, g, 22.0f, 160.0f, 60.0f);
            timer -= dt;
            if (timer <= 0) {
                int pick = cycle++ % 3;
                if (pick == 0) {
                    g.AddSlab(g.player.pos.x, 34.0f, 0.7f);
                    g.AddSlab(g.player.pos.x + 72.0f, 28.0f, 0.9f);
                    g.AddSlab(g.player.pos.x - 72.0f, 28.0f, 0.9f);
                    timer = 1.35f;
                } else if (pick == 1) {
                    laserRight = g.player.pos.x > pos.x;
                    state = BossState::LaserWind;
                    timer = 0.7f;
                    g.audio.Play(g.audio.stomp, 0.85f, 0.55f);
                } else {
                    FireFan(g, {pos.x, pos.y - 54}, {g.player.pos.x, g.player.pos.y - 20}, 215, 5 + phase, 0.18f);
                    timer = 1.2f;
                }
            }
            break;
        }
        case BossId::Okoro: {
            if (shieldT > 0 && state == BossState::Idle) {
                // keep the shield up while winding up / recovering
            }
            if (state == BossState::Idle) {
                MoveGroundToward(*this, dt, g, 28.0f + phase * 6.0f, 90.0f);
                timer -= dt;
                if (timer <= 0) {
                    int pick = cycle % 3;
                    if (pick == 0) {
                        chargeDir = dx > 0 ? 1.0f : -1.0f;
                        state = BossState::ChargeWind;
                        timer = 0.5f;
                        shieldT = 0.9f;
                        Say("HALT.", 1.1f);
                    } else if (pick == 1) {
                        FireFan(g, {pos.x + (facingLeft ? -22.0f : 22.0f), pos.y - 50},
                                {g.player.pos.x, g.player.pos.y - 20}, 225, 5 + phase, 0.19f);
                        if (phase >= 2) shieldT = 0.8f;
                        cycle++;
                        timer = 1.25f;
                    } else {
                        float dir = dx > 0 ? 1.0f : -1.0f;
                        FloorWave(g, pos.x + dir * 40.0f, dir);
                        FireFan(g, {pos.x, pos.y - 52}, {g.player.pos.x, g.player.pos.y - 20}, 205, 3, 0.22f);
                        cycle++;
                        timer = 1.35f;
                    }
                }
            } else if (state == BossState::ChargeWind) {
                if (timer <= 0) {
                    state = BossState::Charge;
                    timer = 0.42f;
                }
            } else if (state == BossState::Charge) {
                pos.x = ClampBossX(*this, pos.x + chargeDir * (270.0f + phase * 20.0f) * dt, 50.0f);
                timer -= dt;
                if (timer <= 0 || pos.x <= arenaStart + 50.5f || pos.x >= arenaStart + VW - 50.5f) {
                    state = BossState::Idle;
                    timer = 1.1f;
                    cycle++;
                }
            }
            break;
        }
        case BossId::HollowSquad: {
            pos.y = baseY + sinf(anim * 1.7f) * 5.0f;
            pos.x = arenaStart + 300.0f + sinf(anim * 0.55f) * 50.0f;
            timer -= dt;
            if (timer <= 0) {
                int pick = cycle++ % 4;
                if (pick == 0) {
                    for (int i = -1; i <= 1; i++)
                        g.SpawnBullet({pos.x + i * 36.0f, pos.y - 58}, {i * 65.0f, -220.0f}, 1,
                                      BulletKind::Missile, false, 175.0f);
                    g.audio.Play(g.audio.missile, 1.0f, 0.45f);
                    timer = 1.65f;
                } else if (pick == 1) {
                    FloorWave(g, pos.x - 50.0f, -1.0f);
                    FloorWave(g, pos.x + 50.0f, 1.0f);
                    FireFan(g, {pos.x, pos.y - 72}, {g.player.pos.x, g.player.pos.y - 20}, 205, 5, 0.2f);
                    timer = 1.45f;
                } else if (pick == 2) {
                    laserRight = g.player.pos.x > pos.x;
                    state = BossState::LaserWind;
                    timer = 0.75f;
                    g.audio.Play(g.audio.stomp, 0.85f, 0.55f);
                } else {
                    FireRadial(g, {pos.x, pos.y - 74}, 8, 118, anim);
                    timer = 1.35f;
                }
            }
            break;
        }
        case BossId::VoiceHorizon: {
            pos.x = arenaStart + 318.0f;
            timer -= dt;
            if (timer <= 0) {
                int pick = cycle++ % 3;
                if (pick == 0) {
                    laserRight = g.player.pos.x > pos.x;
                    state = BossState::LaserWind;
                    timer = 0.72f;
                    g.audio.Play(g.audio.stomp, 0.85f, 0.55f);
                } else if (pick == 1) {
                    FireRadial(g, {pos.x, pos.y - 74}, 10, 116, anim);
                    QueueGhostShots(*this, g, 9.5f, 6);
                    timer = 1.55f;
                } else {
                    FireFan(g, {pos.x - 18, pos.y - 76}, {g.player.pos.x, g.player.pos.y - 20}, 210,
                            5 + phase, 0.18f);
                    timer = 1.25f;
                }
            }
            break;
        }
        case BossId::Calf: {
            float speed = 95.0f + phase * 25.0f;
            if (fabsf(dx) > 150.0f) pos.x += (dx > 0 ? 1.0f : -1.0f) * speed * dt;
            else if (fabsf(dx) < 80.0f) pos.x -= (dx > 0 ? 1.0f : -1.0f) * speed * 0.8f * dt;
            pos.x = ClampBossX(*this, pos.x, 56.0f);
            sub -= dt;
            if (sub <= 0 && bob <= 0) {
                sub = phase >= 2 ? 0.85f : 1.15f;
                sub2 = 270.0f;
                bob = 0.01f;
            }
            HopUpdate(*this, dt);
            if (attackStep > 0) {
                timer -= dt;
                if (timer <= 0) {
                    Vector2 from = {pos.x + (facingLeft ? -20.0f : 20.0f), pos.y - 34.0f};
                    FireAimed(g, from, {g.player.pos.x, g.player.pos.y - 20}, 255, 4);
                    g.audio.Play(g.audio.enemyShoot, 1.0f, 0.4f);
                    attackStep--;
                    timer = 0.15f;
                }
            } else {
                timer -= dt;
                if (timer <= 0) {
                    int pick = cycle++ % 3;
                    if (pick == 0) {
                        QueueGhostShots(*this, g, 9.5f, 5);
                        FireRadial(g, {pos.x, pos.y - 34}, 4 + phase, 102, anim);
                        timer = 1.45f;
                    } else {
                        attackStep = 2 + phase;
                        timer = 0.0f;
                    }
                }
            }
            break;
        }
        case BossId::FairCopy: {
            if (state == BossState::Idle) {
                MoveGroundToward(*this, dt, g, 26.0f + phase * 8.0f, 85.0f);
                timer -= dt;
                if (timer <= 0) {
                    int picks = phase >= 2 ? 4 : 3;
                    int pick = cycle++ % picks;
                    if (pick == 0) {
                        Vector2 from = {pos.x + (facingLeft ? -20.0f : 20.0f), pos.y - 48.0f};
                        FireFan(g, from, {g.player.pos.x, g.player.pos.y - 20}, 230,
                                5 + phase * 2, 0.15f);
                        g.audio.Play(g.audio.enemyShoot, 0.95f, 0.45f);
                        timer = 1.15f;
                    } else if (pick == 1) {
                        QueueGhostShots(*this, g, 9.5f, 8);
                        FireRadial(g, {pos.x, pos.y - 58}, 6 + phase, 115, anim);
                        Say("ROOK. ROOK. ROOK.", 1.4f);
                        timer = 1.55f;
                    } else if (pick == 2) {
                        chargeDir = dx > 0 ? 1.0f : -1.0f;
                        state = BossState::ChargeWind;
                        timer = 0.36f;
                    } else {
                        float dir = dx > 0 ? 1.0f : -1.0f;
                        FloorWave(g, pos.x + dir * 40.0f, dir);
                        FloorWave(g, pos.x - dir * 40.0f, -dir);
                        for (int i = -1; i <= 1; i++)
                            FireLob(g, {pos.x, pos.y - 64}, {g.player.pos.x + i * 36.0f, g.player.pos.y - 10},
                                    220.0f, 0.78f + i * 0.07f);
                        timer = 1.35f;
                    }
                }
            } else if (state == BossState::ChargeWind) {
                if (timer <= 0) {
                    state = BossState::Charge;
                    timer = 0.4f;
                }
            } else if (state == BossState::Charge) {
                pos.x = ClampBossX(*this, pos.x + chargeDir * (310.0f + phase * 25.0f) * dt, 50.0f);
                sub -= dt;
                if (sub <= 0) { sub = 0.045f; g.SpawnBurst({pos.x, pos.y - 24}, {120, 220, 230, 255}, 2, 60, 80); }
                timer -= dt;
                if (timer <= 0 || pos.x <= arenaStart + 50.5f || pos.x >= arenaStart + VW - 50.5f) {
                    state = BossState::Idle;
                    timer = 0.95f;
                }
            }
            break;
        }
        default: break;
    }
}

void Boss::Draw(const Art& a) const
{
    if ((!active && !dying) || dead) return;
    const BossDef& d = GetBossDef(id);
    const Texture2D& tex = a.boss[(int)id];
    if (tex.id == 0) return;

    float yoff = 0.0f;
    if (state == BossState::StompWind || state == BossState::ChargeWind) yoff = -3.0f;
    else if (state == BossState::Stomp) yoff = 2.0f;
    Color tint = flash > 0 ? Color{255, 148, 148, 255} : WHITE;
    if (shieldT > 0 && flash <= 0) tint = Color{170, 220, 255, 255};
    if (staggerT > 0 && flash <= 0) tint = Color{150, 235, 250, 255};

    if (d.legacy) {
        float ox = 85, oy = 132;
        if (id == BossId::Skua) { ox = 80; oy = 92; }
        else if (id == BossId::Bulwark) { ox = 75; oy = 94; }
        else if (id == BossId::Lancer) { ox = 75; oy = 128; }
        Sprite(tex, pos.x - ox, pos.y - oy + yoff, !facingLeft, tint);
    } else {
        Sprite(tex, pos.x - d.texW * 0.5f, pos.y - d.texH + yoff, !facingLeft, tint);
        if (shieldT > 0) {
            DrawRectangleLinesEx({pos.x - d.texW * 0.5f - 4, pos.y - d.texH - 4,
                                  (float)d.texW + 8, (float)d.texH + 8}, 2, {120, 210, 255, 190});
        }
    }

    if (state == BossState::LaserWind || state == BossState::Laser) {
        bool drawn = !d.legacy || id == BossId::Lancer || id == BossId::Mammoth;
        if (drawn) {
            float y = BeamY();
            float half = BeamHalf(id);
            float x0 = laserRight ? pos.x + half : arenaStart;
            float x1 = laserRight ? arenaStart + VW : pos.x - half;
            float left = std::min(x0, x1);
            float width = fabsf(x1 - x0);
            if (state == BossState::LaserWind) {
                int alpha = 110 + (int)(sinf(anim * 42.0f) * 70);
                DrawRectangle((int)left, (int)y, (int)width, 1,
                              {255, 70, 70, (unsigned char)std::clamp(alpha, 40, 200)});
            } else {
                DrawRectangle((int)left, (int)y - 4, (int)width, 14, {255, 80, 40, 80});
                DrawRectangle((int)left, (int)y, (int)width, 6, {255, 188, 80, 220});
                DrawRectangle((int)left, (int)y + 1, (int)width, 2, WHITE);
                for (int i = 0; i < 4; i++)
                    DrawRectangle((int)left + i * 37, (int)y - 2, 3, 3, {255, 120, 60, 255});
            }
        }
    }
}
