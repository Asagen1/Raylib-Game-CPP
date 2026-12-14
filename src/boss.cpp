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
    return {pos.x - 66, pos.y - 122, 132, 120};
}

Rectangle Boss::Core() const
{
    return {pos.x - 40, pos.y - 104, 54, 50};
}

void Boss::Reset(Vector2 p)
{
    pos = p;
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
                         pos.y - (float)GetRandomValue(10, 115)},
                        0.8f + GetRandomValue(0, 40) / 100.0f);
        }
        g.shake = fmaxf(g.shake, 4.0f);
        if (deathT <= 0) {
            dead = true;
            active = false;
            g.scene = Scene::Clear;
            g.clearTimer = 0;
            g.bullets.clear();
            g.bossFight = false;
            g.audio.Play(g.audio.clearSfx, 1.0f, 0.8f);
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
        g.SpawnBurst({pos.x, pos.y - 70}, {255, 190, 90, 255}, 22, 200, 260);
    }

    float dx = g.player.pos.x - pos.x;
    facingLeft = dx < 0;
    timer -= dt;

    switch (state) {
        case BossState::Idle:
            if (fabsf(dx) > 115.0f && pos.x > 2540.0f)
                pos.x -= (16.0f + phase * 6.0f) * dt;
            if (timer <= 0) {
                fired = 0;
                if (phase == 1) {
                    if (cycle++ % 3 == 2) {
                        state = BossState::Burst;
                        timer = 0.0f;
                    } else {
                        state = BossState::StompWind;
                        timer = 0.55f;
                    }
                } else if (phase == 2) {
                    state = (cycle++ % 2 == 0) ? BossState::Burst : BossState::Missiles;
                    timer = 0.0f;
                } else {
                    int pick = cycle++ % 3;
                    state = pick == 0 ? BossState::LaserWind
                                      : (pick == 1 ? BossState::Missiles : BossState::Burst);
                    timer = pick == 0 ? 0.9f : 0.0f;
                }
            }
            break;

        case BossState::StompWind:
            if (timer <= 0) {
                state = BossState::Stomp;
                timer = 0.28f;
                g.shake = 8;
                g.audio.Play(g.audio.stomp, 0.95f, 0.9f);
                g.SpawnBullet({pos.x - 70, 220}, {-255, 0}, 1, BulletKind::Shockwave, false);
                g.SpawnBurst({pos.x - 60, 222}, {230, 200, 150, 255}, 14, 140, 240);
            }
            break;

        case BossState::Stomp:
            if (timer <= 0) {
                state = BossState::Idle;
                timer = 1.7f - phase * 0.2f;
            }
            break;

        case BossState::Burst:
            if (fired < 3) {
                if (timer <= 0) {
                    Vector2 from = {pos.x - 78, pos.y - 74};
                    Vector2 to = {g.player.pos.x, g.player.pos.y - 20};
                    Vector2 v = AimAt(from, to, 250.0f);
                    v.x += (float)GetRandomValue(-18, 18);
                    v.y += (float)GetRandomValue(-18, 18);
                    g.SpawnBullet(from, v, 1, BulletKind::Enemy, false);
                    g.SpawnBoom(from, 0.35f, true);
                    g.audio.Play(g.audio.enemyShoot, 0.8f, 0.4f);
                    fired++;
                    timer = 0.17f;
                }
            } else {
                state = BossState::Idle;
                timer = 1.4f;
            }
            break;

        case BossState::Missiles:
            if (fired < 3) {
                if (timer <= 0) {
                    Vector2 from = {pos.x - 16, pos.y - 104};
                    g.SpawnBullet(from, {-55.0f + GetRandomValue(-15, 15), -235.0f}, 1,
                                  BulletKind::Missile, false, 175.0f);
                    g.audio.Play(g.audio.missile, 1.0f, 0.5f);
                    fired++;
                    timer = 0.24f;
                }
            } else {
                state = BossState::Idle;
                timer = 1.7f;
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
            Rectangle beam = {2400, pos.y - 32, pos.x - 84 - 2400, 6};
            if (!g.player.dead && g.player.invuln <= 0 &&
                CheckCollisionRecs(beam, g.player.Hitbox())) {
                g.DamagePlayer(1);
            }
            if (timer <= 0) {
                state = BossState::Idle;
                timer = 2.1f;
            }
            break;
        }

        case BossState::Dying:
            break;
    }
}

void Boss::Draw(const Art& a) const
{
    if ((!active && !dying) || dead) return;

    float yoff = state == BossState::StompWind ? -4.0f
               : (state == BossState::Stomp ? 2.0f : 0.0f);
    Color tint = flash > 0 ? Color{255, 148, 148, 255} : WHITE;
    Sprite(a.boss, pos.x - 85, pos.y - 132 + yoff, !facingLeft, tint);

    if (state == BossState::LaserWind) {
        float y = pos.y - 32;
        int alpha = 110 + (int)(sinf(anim * 42.0f) * 70);
        DrawRectangle((int)2400, (int)y, (int)(pos.x - 84 - 2400), 1,
                      {255, 70, 70, (unsigned char)std::clamp(alpha, 40, 200)});
    } else if (state == BossState::Laser) {
        float y = pos.y - 32;
        DrawRectangle((int)2400, (int)y - 4, (int)(pos.x - 84 - 2400), 14, {255, 80, 40, 80});
        DrawRectangle((int)2400, (int)y, (int)(pos.x - 84 - 2400), 6, {255, 188, 80, 220});
        DrawRectangle((int)2400, (int)y + 1, (int)(pos.x - 84 - 2400), 2, WHITE);
        for (int i = 0; i < 4; i++)
            DrawRectangle((int)2400 + i * 37, (int)y - 2, 3, 3, {255, 120, 60, 255});
    }
}
