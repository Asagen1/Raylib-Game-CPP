#include "game.hpp"
#include "ui.hpp"
#include <algorithm>
#include <cmath>

static Vector2 AimAt(Vector2 from, Vector2 to, float speed)
{
    Vector2 d = {to.x - from.x, to.y - from.y};
    float len = sqrtf(d.x * d.x + d.y * d.y);
    if (len < 0.001f) return {0, 0};
    return {d.x / len * speed, d.y / len * speed};
}

Rectangle Boss::Hitbox() const
{
    switch (type) {
        case BossType::Gunship: return {pos.x - 75, pos.y - 80, 150, 70};
        case BossType::Tank: return {pos.x - 70, pos.y - 74, 140, 74};
        case BossType::Walker: return {pos.x - 65, pos.y - 110, 130, 110};
        default: return {pos.x - 66, pos.y - 122, 132, 120};
    }
}

Rectangle Boss::Core() const
{
    switch (type) {
        case BossType::Gunship: return {pos.x - 30, pos.y - 68, 55, 36};
        case BossType::Tank: return {pos.x - 28, pos.y - 62, 50, 38};
        case BossType::Walker: return {pos.x - 30, pos.y - 88, 50, 48};
        default: return {pos.x - 40, pos.y - 104, 54, 50};
    }
}

void Boss::Reset(BossType t, Vector2 p, float arena)
{
    type = t;
    pos = p;
    arenaStart = arena;
    maxHp = t == BossType::Gunship ? 480.0f
          : t == BossType::Tank ? 640.0f
          : t == BossType::Walker ? 800.0f
          : 1000.0f;
    hp = maxHp;
    phase = 1;
    state = BossState::Idle;
    timer = 1.3f;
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
}

void Boss::Update(float dt, Game& g)
{
    if (!active || dead) return;
    anim += dt;
    if (flash > 0) flash -= dt;

    if (dying) {
        deathT -= dt;
        if (GetRandomValue(0, 2) == 0) {
            g.SpawnBoom({pos.x + (float)GetRandomValue(-70, 70),
                         pos.y - (float)GetRandomValue(10, 110)},
                        0.8f + GetRandomValue(0, 40) / 100.0f);
        }
        g.shake = fmaxf(g.shake, 4.0f);
        if (deathT <= 0) {
            dead = true;
            active = false;
            g.OnBossDefeated();
        }
        return;
    }

    float frac = hp / maxHp;
    int ph = frac > 0.66f ? 1 : (frac > 0.33f ? 2 : 3);
    if (ph > phase) {
        phase = ph;
        flash = 0.45f;
        g.shake = 8;
        g.audio.Play(g.audio.stomp, 0.75f, 0.9f);
        g.SpawnBurst({pos.x, pos.y - 60}, {255, 190, 90, 255}, 22, 200, 260);
    }

    float dx = g.player.pos.x - pos.x;
    facingLeft = dx < 0;

    if (type == BossType::Gunship) {
        pos.x = arenaStart + 300.0f + sinf(anim * 0.7f) * 55.0f;
        pos.y = 150.0f + sinf(anim * 1.5f) * 12.0f;
    } else if (fabsf(dx) > 120.0f) {
        float speed = type == BossType::Tank ? 28.0f
                    : type == BossType::Walker ? 20.0f
                    : 16.0f + phase * 6.0f;
        float dir = dx < 0 ? -1.0f : 1.0f;
        float nx = pos.x + dir * speed * dt;
        pos.x = std::clamp(nx, arenaStart + 180.0f, arenaStart + VW - 110.0f);
    }

    if (!g.player.dead && g.player.invuln <= 0 &&
        CheckCollisionRecs(Hitbox(), g.player.Hitbox())) {
        g.DamagePlayer(1);
    }

    timer -= dt;

    switch (state) {
        case BossState::Idle:
            if (timer <= 0) {
                fired = 0;
                if (type == BossType::Gunship) {
                    state = (cycle++ % 3 == 2) ? BossState::Missiles : BossState::Burst;
                    timer = 0.0f;
                } else if (type == BossType::Tank) {
                    int pick = cycle++ % 3;
                    state = pick == 0 ? BossState::Burst
                          : pick == 1 ? BossState::Missiles : BossState::StompWind;
                    timer = pick == 2 ? 0.5f : 0.0f;
                } else if (type == BossType::Walker) {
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
            if (fired < ((type == BossType::Gunship && phase >= 3) ? 5 : 3)) {
                if (timer <= 0) {
                    Vector2 from;
                    switch (type) {
                        case BossType::Gunship: from = {pos.x - 30, pos.y - 30}; break;
                        case BossType::Tank: from = {pos.x - 55, pos.y - 45}; break;
                        case BossType::Walker: from = {pos.x - 55, pos.y - 70}; break;
                        default: from = {pos.x - 78, pos.y - 74}; break;
                    }
                    Vector2 to = {g.player.pos.x, g.player.pos.y - 20};
                    Vector2 v = AimAt(from, to, type == BossType::Gunship ? 270.0f : 250.0f);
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
                    Vector2 from;
                    Vector2 vel;
                    switch (type) {
                        case BossType::Gunship:
                            from = {pos.x - 20, pos.y - 35};
                            vel = {-40.0f, -200.0f};
                            break;
                        case BossType::Tank:
                            from = {pos.x - 62, pos.y - 52};
                            vel = {-90.0f, -210.0f};
                            break;
                        case BossType::Walker:
                            from = {pos.x - 16, pos.y - 70};
                            vel = {-55.0f, -230.0f};
                            break;
                        default:
                            from = {pos.x - 16, pos.y - 104};
                            vel = {-55.0f, -235.0f};
                            break;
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
            float beamY = pos.y - (type == BossType::Walker ? 34.0f : 32.0f);
            float x0 = laserRight ? pos.x + 75.0f : arenaStart;
            float x1 = laserRight ? arenaStart + VW : pos.x - 75.0f;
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

        case BossState::Dying:
            break;
    }
}

void Boss::Draw(const Art& a, int act) const
{
    if ((!active && !dying) || dead) return;

    int skin = std::clamp(act, 1, 5) - 1;
    float yoff = (state == BossState::StompWind && type != BossType::Gunship) ? -4.0f
               : (state == BossState::Stomp ? 2.0f : 0.0f);
    Color tint = flash > 0 ? Color{255, 148, 148, 255} : WHITE;

    const Texture2D* tex = &a.bossMammoth[skin];
    float ox = 85, oy = 132;
    if (type == BossType::Gunship) {
        tex = &a.bossGunship[skin];
        ox = 80;
        oy = 92;
    } else if (type == BossType::Tank) {
        tex = &a.bossTank[skin];
        ox = 75;
        oy = 94;
    } else if (type == BossType::Walker) {
        tex = &a.bossWalker[skin];
        ox = 75;
        oy = 128;
    }
    Sprite(*tex, pos.x - ox, pos.y - oy + yoff, !facingLeft, tint);

    if ((type == BossType::Walker || type == BossType::Mammoth) &&
        (state == BossState::LaserWind || state == BossState::Laser)) {
        float y = pos.y - (type == BossType::Walker ? 34.0f : 32.0f);
        float x0 = laserRight ? pos.x + 75.0f : arenaStart;
        float x1 = laserRight ? arenaStart + VW : pos.x - 75.0f;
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
