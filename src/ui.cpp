#include "ui.hpp"
#include "art.hpp"
#include <cstring>

static const char* ORDER = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.:-/'!? ,\"";
static const Color ACCENT = {242, 193, 78, 255};

int TextW(const char* s, int scale)
{
    return (int)strlen(s) * 6 * scale;
}

void Text(const Art& a, const char* s, float x, float y, float scale, Color c)
{
    float cx = x;
    for (const char* p = s; *p; ++p) {
        char ch = *p;
        if (ch >= 'a' && ch <= 'z') ch -= 32;
        int idx = (int)(strchr(ORDER, ' ') - ORDER);
        for (int i = 0; ORDER[i]; ++i) {
            if (ORDER[i] == ch) {
                idx = i;
                break;
            }
        }
        Rectangle src = {(float)(idx % 16) * 6, (float)(idx / 16) * 8, 6, 8};
        Rectangle dst = {cx, y, 6.0f * scale, 8.0f * scale};
        DrawTexturePro(a.font, src, dst, {0, 0}, 0, c);
        cx += 6.0f * scale;
    }
}

void Panel(float x, float y, float w, float h)
{
    DrawRectangle((int)x + 2, (int)y + 3, (int)w, (int)h, {0, 0, 0, 120});
    DrawRectangle((int)x, (int)y, (int)w, (int)h, {12, 12, 22, 226});
    DrawRectangleLinesEx({x, y, w, h}, 1, ACCENT);
    DrawRectangle((int)x + 1, (int)y + 1, (int)w - 2, 1, {70, 62, 92, 255});
}

void BevelFrame(int x, int y, int w, int h, Color fill)
{
    DrawRectangle(x + 2, y + 3, w, h, {0, 0, 0, 110});
    DrawRectangle(x, y, w, h, {214, 170, 68, 255});
    DrawRectangle(x + 1, y + 1, w - 2, h - 2, {26, 34, 42, 255});
    DrawRectangle(x + 2, y + 2, w - 4, h - 4, {98, 112, 126, 255});
    DrawRectangle(x + 3, y + 3, w - 6, h - 6, {18, 24, 30, 255});
    DrawRectangle(x + 4, y + 4, w - 8, h - 8, fill);
}

void TextShadow(const Art& a, const char* s, float x, float y, int scale, Color c)
{
    Color outline = {6, 6, 10, 220};
    Text(a, s, x - 1, y, scale, outline);
    Text(a, s, x + 1, y, scale, outline);
    Text(a, s, x, y - 1, scale, outline);
    Text(a, s, x, y + 1, scale, outline);
    Text(a, s, x + 2, y + 2, scale, {0, 0, 0, 180});
    Text(a, s, x, y, scale, c);
}

void Sprite(const Texture2D& t, float x, float y, bool flip, Color tint, float scale)
{
    if (t.id == 0) return;
    Rectangle src = {(float)t.width, 0, -(float)t.width, (float)t.height};
    if (!flip) src = {0, 0, (float)t.width, (float)t.height};
    Rectangle dst = {x, y, t.width * scale, t.height * scale};
    DrawTexturePro(t, src, dst, {0, 0}, 0, tint);
}
