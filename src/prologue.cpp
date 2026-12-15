#include "game.hpp"
#include "ui.hpp"
#include "art.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>

namespace {

constexpr float SHOT_SEA = 6.0f;
constexpr float SHOT_ATOLL = 5.5f;
constexpr float SHOT_BEACH = 5.5f;
constexpr float SHOT_TITLE = 4.0f;
constexpr float PROLOGUE_LEN = SHOT_SEA + SHOT_ATOLL + SHOT_BEACH + SHOT_TITLE;

Color FadeColor(Color c, float a)
{
    c.a = (unsigned char)(c.a * std::clamp(a, 0.0f, 1.0f));
    return c;
}

float Window(float t, float start, float end, float fade = 0.35f)
{
    if (t <= start || t >= end) return 0.0f;
    return std::clamp(std::min((t - start) / fade, (end - t) / fade), 0.0f, 1.0f);
}

void CenteredText(const Art& art, const char* text, float y, float scale, Color color, float alpha)
{
    if (alpha <= 0.001f) return;
    int w = (int)(strlen(text) * 6 * scale);
    int x = (int)((VW - w) * 0.5f);
    Color outline = {6, 8, 12, (unsigned char)(210 * alpha)};
    Text(art, text, x - 1.0f, y, scale, outline);
    Text(art, text, x + 1.0f, y, scale, outline);
    Text(art, text, x, y - 1.0f, scale, outline);
    Text(art, text, x, y + 1.0f, scale, outline);
    Text(art, text, x + 2.0f, y + 2.0f, scale, {0, 0, 0, (unsigned char)(130 * alpha)});
    Text(art, text, (float)x, y, scale, FadeColor(color, alpha));
}

void CaptionBand()
{
    for (int i = 0; i < 8; i++)
        DrawRectangle(0, 214 + i * 7, (int)VW, 7, {5, 8, 14, (unsigned char)(8 + i * 18)});
}

void SkipPrompt(const Art& art, float alpha = 1.0f)
{
    const char* text = "ENTER - SKIP";
    int w = TextW(text, 1);
    int x = (int)VW - 12 - w;
    int y = 255;
    Color sh = {6, 8, 12, (unsigned char)(170 * alpha)};
    Text(art, text, (float)x - 1, (float)y, 1, sh);
    Text(art, text, (float)x + 1, (float)y, 1, sh);
    Text(art, text, (float)x, (float)y - 1, 1, sh);
    Text(art, text, (float)x, (float)y + 1, 1, sh);
    Text(art, text, (float)x, (float)y, 1, {166, 176, 188, (unsigned char)(225 * alpha)});
}

float ShotFadeColor(float u, float duration)
{
    float a = 0.0f;
    if (u < 0.3f) a = std::max(a, 1.0f - u / 0.3f);
    if (u > duration - 0.35f) a = std::max(a, (u - (duration - 0.35f)) / 0.35f);
    return std::clamp(a, 0.0f, 1.0f);
}

void DrawShotSea(const Game& g, float u)
{
    const Art& art = g.art;
    DrawTexture(art.prologueSea, 0, 0, WHITE);

    // Gulls drifting over the approach.
    for (int i = 0; i < 3; i++) {
        float bx = 78.0f + i * 56.0f + u * (3.0f + i);
        float by = 76.0f - i * 7.0f + sinf(u * 1.6f + i * 1.3f) * 3.0f;
        float flap = sinf(u * 7.0f + i) * 1.5f;
        DrawLineEx({bx - 3.0f, by}, {bx, by + 2.0f + flap}, 1.0f, {30, 30, 62, 220});
        DrawLineEx({bx, by + 2.0f + flap}, {bx + 3.0f, by}, 1.0f, {30, 30, 62, 220});
    }

    // Animated warm glints in the sun's reflection.
    for (int i = 0; i < 9; i++) {
        float ph = u * 1.9f + i * 0.95f;
        int yy = 158 + i * 9;
        int dx = (int)(sinf(ph) * (6 + i * 2));
        int len = 6 + (i % 3) * 4;
        unsigned char a = (unsigned char)(100 + 55 * sinf(ph * 2.1f));
        DrawRectangle(356 + dx - len / 2, yy, len, 1, {255, 206, 138, a});
    }

    // The Kittiwake crosses toward the atoll, leaving a small wake.
    float travel = std::clamp(u / SHOT_SEA, 0.0f, 1.0f);
    float bx = 18.0f + travel * 178.0f;
    float by = 162.0f + sinf(u * 2.3f) * 1.6f + travel * 11.0f;
    for (int i = 0; i < 5; i++) {
        float ph = fmodf(u * 1.5f + i * 0.23f, 1.0f);
        int wx = (int)(bx - 5.0f - ph * 26.0f - i * 2.0f);
        int wy = (int)(by + 23.0f + (i % 2));
        DrawRectangle(wx, wy, 4 + i * 2, 1,
                      {176, 170, 196, (unsigned char)(120 * (1.0f - ph))});
    }
    DrawTexture(art.prologueBoat, (int)bx, (int)by, WHITE);

    CaptionBand();
    CenteredText(art, "MERIDIAN ATOLL - NORTH SHORE", 243.0f, 1.0f,
                 {180, 190, 202, 255}, Window(u, 0.5f, 3.1f));
    CenteredText(art, "THE KITTIWAKE COMES IN ON THE EVENING TIDE.", 243.0f, 1.0f,
                 {240, 234, 220, 255}, Window(u, 3.25f, 5.75f));
    SkipPrompt(art);
    float fade = ShotFadeColor(u, SHOT_SEA);
    if (fade > 0.0f) DrawRectangle(0, 0, (int)VW, (int)VH, {0, 0, 0, (unsigned char)(fade * 255)});
}

struct Lamp {
    int x, y;
    float on;
    Color color;
};

void DrawShotAtoll(const Game& g, float u)
{
    const Art& art = g.art;
    DrawTexture(art.prologueAtoll, 0, 0, WHITE);

    // Radar sweeps from the two big dishes (angles here are in degrees).
    float ang1 = u * 90.0f - 40.0f;
    DrawCircleSector({252.0f, 94.0f}, 82.0f, ang1 - 9.0f, ang1 + 9.0f, 12, {130, 215, 235, 58});
    float ang2 = -u * 64.0f + 25.0f;
    DrawCircleSector({136.0f, 118.0f}, 58.0f, ang2 - 10.0f, ang2 + 10.0f, 10, {130, 215, 235, 48});

    // Island systems wake up one by one.
    static const Lamp lamps[] = {
        {246, 51, 0.55f, {236, 72, 62, 255}},
        {136, 118, 0.95f, {236, 72, 62, 255}},
        {430, 136, 1.25f, {236, 72, 62, 255}},
        {174, 194, 1.55f, {242, 193, 78, 255}},
        {252, 94, 1.85f, {236, 72, 62, 255}},
        {200, 194, 2.10f, {242, 193, 78, 255}},
        {226, 194, 2.30f, {242, 193, 78, 255}},
        {360, 122, 2.55f, {236, 72, 62, 255}},
        {304, 194, 2.75f, {242, 193, 78, 255}},
        {70, 210, 3.00f, {242, 193, 78, 255}},
        {326, 194, 3.20f, {242, 193, 78, 255}},
        {412, 106, 3.45f, {236, 72, 62, 255}},
    };
    for (int i = 0; i < (int)(sizeof(lamps) / sizeof(lamps[0])); i++) {
        const Lamp& l = lamps[i];
        if (u < l.on) continue;
        float age = u - l.on;
        float k = std::clamp(age / 0.2f, 0.0f, 1.0f);
        float pulse = 0.62f + 0.38f * sinf(age * 7.0f + i * 1.7f);
        DrawCircle(l.x, l.y, 4.5f, {l.color.r, l.color.g, l.color.b, (unsigned char)(26 * k)});
        DrawRectangle(l.x - 1, l.y - 1, 3, 3, FadeColor(l.color, k));
        DrawRectangle(l.x, l.y, 1, 1, {255, 248, 220, (unsigned char)(230 * k * pulse)});
        if (age < 0.4f) {
            float f = 1.0f - age / 0.4f;
            DrawRectangle(l.x - 7, l.y, 15, 1, {255, 240, 210, (unsigned char)(180 * f)});
            DrawRectangle(l.x, l.y - 7, 1, 15, {255, 240, 210, (unsigned char)(180 * f)});
        }
    }

    CaptionBand();
    CenteredText(art, "THE ATOLL HAS BEEN DARK FOR A YEAR.", 243.0f, 1.0f,
                 {240, 234, 220, 255}, Window(u, 0.6f, 3.0f));
    CenteredText(art, "TONIGHT, SOMETHING IS LISTENING.", 243.0f, 1.0f,
                 {240, 234, 220, 255}, Window(u, 3.2f, 5.25f));
    SkipPrompt(art);
    float fade = ShotFadeColor(u, SHOT_ATOLL);
    if (fade > 0.0f) DrawRectangle(0, 0, (int)VW, (int)VH, {0, 0, 0, (unsigned char)(fade * 255)});
}

void DrawShotBeach(const Game& g, float u)
{
    const Art& art = g.art;
    DrawTexture(art.prologueBeach, 0, 0, WHITE);

    // Searchlight from the headland station sweeps the shore.
    float sweep = 150.0f + 170.0f * (0.5f + 0.5f * sinf(u * 1.7f - 0.9f));
    Vector2 src = {430.0f, 108.0f};
    for (int i = -2; i <= 2; i++) {
        Vector2 dst = {sweep + i * 11.0f, 240.0f};
        DrawLineEx(src, dst, 1.0f, {200, 220, 235, (unsigned char)(i == 0 ? 78 : 24)});
    }

    DrawTexture(art.prologueWreck, 36, 202, WHITE);

    // Rook walks inland from the wreck.
    float walk = std::clamp(u / (SHOT_BEACH - 0.8f), 0.0f, 1.0f);
    float rx = 148.0f + walk * 172.0f;
    float baseY = 240.0f;
    float bob = fabsf(sinf(u * 10.5f)) * 1.0f;
    DrawEllipse((int)rx, (int)baseY + 1.0f, 11.0f, 3.0f, {0, 0, 0, 70});
    Sprite(art.playerRun[((int)(u * 9.0f)) % 4], rx - 24.0f, baseY - 52.0f - bob, false, WHITE);

    // The battery's lock-on catches up a beat late.
    float lockA = std::clamp(1.0f - fabsf(sweep - rx) / 24.0f, 0.0f, 1.0f);
    if (u > 1.2f && lockA > 0.2f) {
        Color rc = {238, 74, 64, (unsigned char)(215 * lockA)};
        int cx = (int)rx, cy = (int)(baseY - 24.0f);
        DrawRectangle(cx - 12, cy - 16, 5, 1, rc);
        DrawRectangle(cx - 12, cy - 16, 1, 5, rc);
        DrawRectangle(cx + 8, cy - 16, 5, 1, rc);
        DrawRectangle(cx + 12, cy - 16, 1, 5, rc);
        DrawRectangle(cx - 12, cy + 16, 5, 1, rc);
        DrawRectangle(cx - 12, cy + 12, 1, 5, rc);
        DrawRectangle(cx + 8, cy + 16, 5, 1, rc);
        DrawRectangle(cx + 12, cy + 12, 1, 5, rc);
        DrawRectangle(cx - 1, cy - 1, 3, 3, {255, 238, 220, (unsigned char)(220 * lockA)});
    }

    CaptionBand();
    CenteredText(art, "NO HARBOR LIGHTS. NO ANSWER ON THE RADIO.", 243.0f, 1.0f,
                 {240, 234, 220, 255}, Window(u, 0.6f, 3.0f));
    CenteredText(art, "ONLY THE GUNS - TURNING A SECOND LATE.", 243.0f, 1.0f,
                 {240, 234, 220, 255}, Window(u, 3.2f, 5.25f));
    SkipPrompt(art);
    float fade = ShotFadeColor(u, SHOT_BEACH);
    if (fade > 0.0f) DrawRectangle(0, 0, (int)VW, (int)VH, {0, 0, 0, (unsigned char)(fade * 255)});
}

void DrawShotTitle(const Game& g, float u)
{
    const Art& art = g.art;
    DrawRectangle(0, 0, (int)VW, (int)VH, {7, 9, 15, 255});

    float alpha = std::clamp((u - 0.12f) / 0.65f, 0.0f, 1.0f);
    float out = std::clamp((SHOT_TITLE - 0.55f - u) / 0.5f, 0.0f, 1.0f);
    alpha = std::min(alpha, out);

    int lx = (int)((VW - art.logo.width) * 0.5f);
    DrawTexture(art.logo, lx, 92, FadeColor(WHITE, alpha));
    DrawRectangle(120, 163, 240, 1, {70, 82, 96, (unsigned char)(170 * alpha)});
    CenteredText(art, "THE SEVENTH WAVE", 176.0f, 2.0f, {240, 234, 220, 255}, alpha);
    DrawRectangle(120, 204, 240, 1, {70, 82, 96, (unsigned char)(170 * alpha)});

    SkipPrompt(art, alpha * 0.8f);
}

} // namespace

void Game::StartPrologue()
{
    prologueT = 0;
    scene = Scene::Prologue;
    fade = 1;
    timer = 0;
    audio.StartMusic(BgmTrack(1));
}

void Game::FinishPrologue()
{
    prologueT = 0;
    BeginAct(1);
}

void Game::UpdatePrologue(float dt, Input& in)
{
    prologueT += dt;
    if (in.confirmPressed || in.cancelPressed || in.pausePressed || prologueT >= PROLOGUE_LEN) {
        FinishPrologue();
    }
}

void Game::DrawPrologue()
{
    ClearBackground({7, 9, 15, 255});
    float t = prologueT;
    if (t < SHOT_SEA) {
        DrawShotSea(*this, t);
    } else if (t < SHOT_SEA + SHOT_ATOLL) {
        DrawShotAtoll(*this, t - SHOT_SEA);
    } else if (t < SHOT_SEA + SHOT_ATOLL + SHOT_BEACH) {
        DrawShotBeach(*this, t - SHOT_SEA - SHOT_ATOLL);
    } else {
        DrawShotTitle(*this, t - SHOT_SEA - SHOT_ATOLL - SHOT_BEACH);
    }
}
