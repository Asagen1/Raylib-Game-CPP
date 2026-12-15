#include "game.hpp"
#include "ui.hpp"
#include <algorithm>
#include <cmath>

Rectangle Player::Hitbox() const
{
    return {pos.x - 7, pos.y - 38, 14, 38};
}

void Player::Reset(Vector2 p)
{
    pos = p;
    vel = {0, 0};
    onGround = false;
    dead = false;
    aimingUp = false;
    coyote = jumpBuf = shootCd = anim = 0;
    invuln = 1.2f;
    deathT = 0;
    slow = 0;
    dashT = dashCd = 0;
    dashDir = 1;
    airDash = false;
    hp = maxHp;
    facingRight = true;
}

void Player::Update(float dt, Game& g)
{
    if (dead) {
        deathT -= dt;
        if (deathT <= 0) {
            if (g.tries > 0) g.Respawn();
            else g.LoseGame();
        }
        return;
    }

    float wasVy = vel.y;
    bool wasGround = onGround;
    if (invuln > 0) invuln -= dt;
    if (shootCd > 0) shootCd -= dt;
    if (slow > 0) slow -= dt;
    if (dashCd > 0) dashCd -= dt;
    anim += dt;
    if (onGround) airDash = false;

    if (g.input.switchPressed) {
        int count = 1 + (unlocked[1] ? 1 : 0) + (unlocked[2] ? 1 : 0);
        if (count > 1) {
            do { weapon = (weapon + 1) % 3; } while (!unlocked[weapon]);
            g.weaponLabelT = 2.5f;
            g.audio.Play(g.audio.uiMove, 1.2f, 0.5f);
        }
    }

    if (g.input.dashPressed && dashCd <= 0 && !(airDash && !onGround)) {
        float dir = (g.input.right ? 1.0f : 0.0f) - (g.input.left ? 1.0f : 0.0f);
        dashDir = dir != 0 ? (int)dir : (facingRight ? 1 : -1);
        facingRight = dashDir > 0;
        dashT = 0.16f;
        dashCd = 0.75f;
        if (!onGround) airDash = true;
        invuln = std::max(invuln, 0.24f);
        vel.y = 0;
        g.audio.Play(g.audio.jump, 1.45f, 0.45f);
        g.SpawnBurst({pos.x, pos.y - 20}, {150, 230, 240, 255}, 6, 90, 40);
    }

    bool dashing = dashT > 0;
    if (dashing) {
        dashT -= dt;
        vel.x = dashDir * 420.0f;
        vel.y = 0;
        g.particles.push_back({{pos.x, pos.y - 20}, {-dashDir * 40.0f, -10.0f},
                               0.18f, 0.18f, 2, 0, {150, 230, 240, 255}});
    } else {
        float spd = slow > 0 ? 0.55f : 1.0f;
        float dir = (g.input.right ? 1.0f : 0.0f) - (g.input.left ? 1.0f : 0.0f);
        if (dir != 0) {
            facingRight = dir > 0;
            vel.x += dir * 900.0f * spd * dt;
        } else {
            float f = 1300.0f * dt;
            if (vel.x > f) vel.x -= f;
            else if (vel.x < -f) vel.x += f;
            else vel.x = 0;
        }
        vel.x = std::clamp(vel.x, -150.0f * spd, 150.0f * spd);
    }
    aimingUp = g.input.up && !dashing;

    if (!dashing) {
        if (g.input.jumpPressed) jumpBuf = 0.12f;
        else jumpBuf -= dt;
        if (onGround) coyote = 0.1f;
        else coyote -= dt;

        if (jumpBuf > 0 && coyote > 0) {
            vel.y = -380.0f;
            onGround = false;
            coyote = 0;
            jumpBuf = 0;
            g.audio.Play(g.audio.jump, 1.0f, 0.55f);
            for (int i = 0; i < 4; i++) {
                g.particles.push_back({{pos.x + (float)GetRandomValue(-6, 6), pos.y - 2},
                                       {(float)GetRandomValue(-35, 35), (float)-GetRandomValue(10, 55)},
                                       0.35f, 0.35f, 3, 260, {176, 164, 142, 255}});
            }
        }
        if (!g.input.jump && vel.y < -150.0f) vel.y = -150.0f;
        vel.y += 1000.0f * dt;
        if (vel.y > 520.0f) vel.y = 520.0f;
    } else {
        jumpBuf = 0;
        coyote = 0;
    }

    pos.x += vel.x * dt;
    Rectangle hb = Hitbox();
    if (g.level.RectSolid(hb)) {
        int y0 = (int)floorf(hb.y / TILE);
        int y1 = (int)floorf((hb.y + hb.height - 1) / TILE);
        if (vel.x > 0) {
            int cx = (int)floorf((hb.x + hb.width - 1) / TILE);
            for (int y = y0; y <= y1; y++)
                if (g.level.Solid(cx, y)) { pos.x = cx * TILE - 7 - 0.01f; break; }
        } else if (vel.x < 0) {
            int cx = (int)floorf(hb.x / TILE);
            for (int y = y0; y <= y1; y++)
                if (g.level.Solid(cx, y)) { pos.x = (cx + 1) * TILE + 7 + 0.01f; break; }
        }
        vel.x = 0;
    }

    pos.y += vel.y * dt;
    onGround = false;
    hb = Hitbox();
    if (g.level.RectSolid(hb)) {
        int x0 = (int)floorf(hb.x / TILE);
        int x1 = (int)floorf((hb.x + hb.width - 1) / TILE);
        if (vel.y > 0) {
            int cy = (int)floorf((hb.y + hb.height - 1) / TILE);
            for (int x = x0; x <= x1; x++)
                if (g.level.Solid(x, cy)) { pos.y = cy * TILE; onGround = true; vel.y = 0; break; }
        } else if (vel.y < 0) {
            int cy = (int)floorf(hb.y / TILE);
            for (int x = x0; x <= x1; x++)
                if (g.level.Solid(x, cy)) { pos.y = (cy + 1) * TILE + 38; vel.y = 0; break; }
        }
    }
    if (!onGround && (g.level.SolidAt(pos.x - 6, pos.y + 1) || g.level.SolidAt(pos.x + 6, pos.y + 1))) {
        // Snap to the floor tile top so standing does not micro-bounce.
        int gy = (int)floorf((pos.y + 1.0f) / TILE);
        pos.y = gy * TILE;
        onGround = true;
        if (vel.y > 0) vel.y = 0;
    }
    if (onGround && !wasGround && wasVy > 260.0f) {
        g.audio.Play(g.audio.land, 1.0f, 0.4f);
        for (int i = 0; i < 3; i++) {
            g.particles.push_back({{pos.x + (float)GetRandomValue(-8, 8), pos.y - 2},
                                   {(float)GetRandomValue(-45, 45), (float)-GetRandomValue(5, 30)},
                                   0.3f, 0.3f, 3, 200, {168, 156, 136, 255}});
        }
    }

    float minX = g.bossFight ? g.arenaStart + 8.0f : 10.0f;
    float maxX = g.bossFight ? g.arenaStart + VW - 16.0f : g.level.w * TILE - 10.0f;
    pos.x = std::clamp(pos.x, minX, maxX);
    if (pos.y > g.level.h * TILE + 40.0f) {
        g.KillPlayer();
        return;
    }

    if (!dead && g.input.shoot && shootCd <= 0 && dashT <= 0) {
        int face = facingRight ? 1 : -1;
        Vector2 bpos, dirVec;
        if (aimingUp) {
            bpos = {pos.x + (facingRight ? 8.0f : -8.0f), pos.y - 44};
            dirVec = {0, -1};
        } else {
            bpos = {pos.x + face * 28.0f, pos.y - 25};
            dirVec = {(float)face, 0};
        }
        if (weapon == 0) {
            shootCd = 0.12f;
            g.SpawnBullet(bpos, {dirVec.x * 520.0f, dirVec.y * 520.0f}, 10, BulletKind::Player, true, 0, 0, 0);
            g.audio.Play(g.audio.shoot, 0.95f + GetRandomValue(0, 8) / 100.0f, 0.42f);
            g.SpawnBoom(bpos, 0.4f, true);
            g.particles.push_back({{bpos.x, bpos.y}, {-dirVec.x * 35.0f, -55.0f}, 0.6f, 0.6f, 2, 320,
                                   {242, 193, 78, 255}});
        } else if (weapon == 1) {
            shootCd = 0.42f;
            float base = atan2f(dirVec.y, dirVec.x);
            for (int i = 0; i < 5; i++) {
                float a = base + ((float)i - 2.0f) * 0.11f;
                g.SpawnBullet(bpos, {cosf(a) * 430.0f, sinf(a) * 430.0f}, 7, BulletKind::Player, true, 0, 0, 1);
            }
            g.audio.Play(g.audio.shoot, 0.68f, 0.5f);
            g.SpawnBoom(bpos, 0.5f, true);
            g.particles.push_back({{bpos.x, bpos.y}, {-dirVec.x * 60.0f, -50.0f}, 0.5f, 0.5f, 3, 280,
                                   {255, 190, 90, 255}});
        } else {
            shootCd = 0.52f;
            g.SpawnBullet(bpos, {dirVec.x * 820.0f, dirVec.y * 820.0f}, 34, BulletKind::Player, true, 0, 1, 2);
            g.audio.Play(g.audio.laser, 1.35f, 0.35f);
            g.SpawnBoom(bpos, 0.55f, true);
            g.particles.push_back({{bpos.x, bpos.y}, {-dirVec.x * 80.0f, -20.0f}, 0.45f, 0.45f, 2, 120,
                                   {120, 240, 250, 255}});
        }
    }
}

void Player::Draw(const Art& a) const
{
    if (dead) return;
    Color tint = WHITE;
    if (dashT > 0) tint = {170, 240, 250, 255};
    else if (invuln > 0 && ((int)(invuln * 20) % 2 == 0)) tint = {255, 255, 255, 150};

    const Texture2D* tex = &a.playerIdle;
    if (aimingUp && onGround) tex = &a.playerAimUp;
    else if (!onGround && dashT <= 0) tex = &a.playerJump;
    else if (shootCd > 0.05f) tex = &a.playerShoot;
    else if (fabsf(vel.x) > 12.0f) tex = &a.playerRun[(int)(anim * 10) % 4];

    Sprite(*tex, pos.x - 24, pos.y - 52, !facingRight, tint);
}
