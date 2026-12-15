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

Rectangle Enemy::Hitbox() const
{
    switch (type) {
        case EnemyType::Grunt: return {pos.x - 11, pos.y - 38, 22, 38};
        case EnemyType::Turret: return {pos.x - 17, pos.y - 30, 34, 30};
        default: return {pos.x - 15, pos.y - 9, 30, 18};
    }
}

void Enemy::Update(float dt, Game& g)
{
    if (!alive || !active) return;
    if (flash > 0) flash -= dt;
    anim += dt;
    timer -= dt;

    float dx = g.player.pos.x - pos.x;
    float dy = g.player.pos.y - pos.y;
    facingRight = dx > 0;
    int act = std::clamp(g.actIndex, 1, ACT_COUNT);

    if (type == EnemyType::Grunt) {
        bool sees = fabsf(dx) < 330.0f && fabsf(dy) < 50.0f;
        if (sees) {
            if (timer <= 0) {
                Vector2 from = {pos.x + (facingRight ? 10.0f : -10.0f), pos.y - 24};
                Vector2 to = {g.player.pos.x, g.player.pos.y - 20};
                g.SpawnBullet(from, AimAt(from, to, 205.0f), 1, BulletKind::Enemy, false);
                g.SpawnBoom(from, 0.3f, true);
                g.audio.Play(g.audio.enemyShoot, 1.15f, 0.3f);
                timer = std::max(1.10f, 1.60f - 0.055f * act) + GetRandomValue(0, 30) / 100.0f;
            }
        } else if (fabsf(dx) < 460.0f && fabsf(dy) < 40.0f) {
            float step = (dx > 0 ? 1.0f : -1.0f) * 38.0f * dt;
            float nx = pos.x + step;
            float probe = nx + (step > 0 ? 8.0f : -8.0f);
            if (!g.level.Solid((int)(probe / TILE), (int)((pos.y - 20) / TILE)) &&
                g.level.SolidAt(probe, pos.y + 4.0f)) {
                pos.x = nx;
            }
        }
    } else if (type == EnemyType::Turret) {
        if (fabsf(dx) < 380.0f && timer <= 0) {
            Vector2 from = {pos.x, pos.y - 20};
            Vector2 to = {g.player.pos.x, g.player.pos.y - 18};
            g.SpawnBullet(from, AimAt(from, to, 235.0f), 1, BulletKind::Enemy, false);
            g.SpawnBoom(from, 0.34f, true);
            g.audio.Play(g.audio.enemyShoot, 0.9f, 0.32f);
            timer = std::max(1.35f, 2.08f - 0.06f * act);
        }
    } else {
        pos.y = origin.y + sinf(anim * 2.2f) * 6.0f;
        float drift = (dx > 0 ? 1.0f : -1.0f) * 9.0f * dt;
        pos.x += drift;
        if (pos.x < origin.x - 40) pos.x = origin.x - 40;
        if (pos.x > origin.x + 40) pos.x = origin.x + 40;
        if (fabsf(dx) < 340.0f && timer <= 0) {
            Vector2 from = {pos.x, pos.y + 8};
            Vector2 to = {g.player.pos.x, g.player.pos.y - 18};
            g.SpawnBullet(from, AimAt(from, to, 195.0f), 1, BulletKind::Enemy, false);
            g.SpawnBoom(from, 0.3f, true);
            g.audio.Play(g.audio.enemyShoot, 1.35f, 0.28f);
            timer = std::max(1.25f, 1.90f - 0.05f * act);
        }
    }

    if (!g.player.dead && g.player.invuln <= 0 && CheckCollisionRecs(Hitbox(), g.player.Hitbox())) {
        g.DamagePlayer(1);
    }
}

void Enemy::Draw(const Art& a, int act) const
{
    if (!alive || !active) return;
    int skin = std::clamp(act, 1, ACT_COUNT) - 1;
    Color tint = flash > 0 ? Color{255, 140, 140, 255} : WHITE;
    if (type == EnemyType::Grunt) {
        int frame = (timer < 0.3f) ? 2 : ((int)(anim * 6) % 2);
        Sprite(a.grunt[skin][frame], pos.x - 17, pos.y - 42, facingRight, tint);
    } else if (type == EnemyType::Turret) {
        Sprite(a.turret[skin], pos.x - 20, pos.y - 34, facingRight, tint);
    } else {
        Sprite(a.drone[skin], pos.x - 19, pos.y - 10, facingRight, tint);
    }
}
