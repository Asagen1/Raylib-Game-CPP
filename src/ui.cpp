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

static void FillRoundRect(int x, int y, int w, int h, int r, Color c)
{
    if (r <= 1 || w < 2 * r + 2 || h < 2 * r + 2) {
        DrawRectangle(x, y, w, h, c);
        return;
    }
    static const int insets[5][4] = {
        {0, 0, 0, 0},
        {0, 0, 0, 0},
        {1, 1, 0, 0},
        {2, 1, 1, 0},
        {3, 2, 1, 1},
    };
    int rows = r > 4 ? 4 : r;
    for (int i = 0; i < rows; i++) {
        int d = insets[rows][i];
        DrawRectangle(x + d, y + i, w - 2 * d, 1, c);
        DrawRectangle(x + d, y + h - 1 - i, w - 2 * d, 1, c);
    }
    DrawRectangle(x, y + rows, w, h - 2 * rows, c);
}

void BevelFrame(int x, int y, int w, int h, Color fill)
{
    // 6px thick rounded bevel in gray tones: dark outer edge, light top-left
    // highlight, mid-gray body, dark inner lip and fill.
    FillRoundRect(x + 2, y + 3, w, h, 4, {0, 0, 0, 105});
    FillRoundRect(x, y, w, h, 4, {20, 24, 30, 255});
    FillRoundRect(x + 1, y + 1, w - 2, h - 2, 3, {158, 168, 180, 255});
    FillRoundRect(x + 3, y + 3, w - 5, h - 5, 3, {102, 112, 124, 255});
    FillRoundRect(x + 4, y + 4, w - 8, h - 8, 2, {26, 32, 40, 255});
    FillRoundRect(x + 6, y + 6, w - 12, h - 12, 1, fill);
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
