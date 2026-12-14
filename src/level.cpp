#include "level.hpp"
#include "art.hpp"
#include "game.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>

struct ThemeColors {
    Color sky, far, mid, tile, overlay;
};

static const ThemeColors THEMES[5] = {
    // Shorefall - permanent sunset
    {WHITE, WHITE, WHITE, WHITE, {255, 130, 50, 12}},
    // The Sky Bleeds - storm over the lagoon
    {{150, 170, 210, 255}, {160, 175, 205, 255}, {150, 165, 195, 255},
     {218, 228, 250, 255}, {20, 30, 60, 50}},
    // The Foundry - firelight and rust
    {{255, 195, 160, 255}, {245, 185, 150, 255}, {230, 160, 130, 255},
     {255, 226, 205, 255}, {80, 30, 10, 35}},
    // The Long March - drowned causeway at dusk
    {{175, 195, 205, 255}, {170, 185, 195, 255}, {155, 170, 185, 255},
     {220, 232, 238, 255}, {20, 50, 50, 30}},
    // The Iron Mammoth - core fortress
    {{205, 135, 135, 255}, {195, 125, 125, 255}, {175, 105, 115, 255},
     {255, 210, 210, 255}, {60, 0, 20, 55}},
};

bool Level::Load(const char* path, int actTheme)
{
    std::ifstream f(path);
    if (!f) return false;
    rows.clear();
    std::string line;
    while (std::getline(f, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        rows.push_back(line);
    }
    if (rows.empty()) return false;
    theme = std::clamp(actTheme, 0, 4);
    h = (int)rows.size();
    w = 0;
    for (auto& r : rows) w = std::max(w, (int)r.size());
    for (auto& r : rows) r.resize(w, '.');

    grunts.clear();
    turrets.clear();
    drones.clear();
    decor.clear();
    checkpoints.clear();
    bossTriggers.clear();
    spawn = {72, 224};
    exitPos = {0, 0};
    hasExit = false;

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            char c = rows[y][x];
            Vector2 feet = {x * TILE + TILE / 2, (y + 1) * TILE};
            switch (c) {
                case 'P': spawn = feet; rows[y][x] = '.'; break;
                case 'E': exitPos = feet; hasExit = true; rows[y][x] = '.'; break;
                case 'B': bossTriggers.push_back({x * TILE, (y + 1) * TILE}); rows[y][x] = '.'; break;
                case 'K': checkpoints.push_back(feet); rows[y][x] = '.'; break;
                case 'G': grunts.push_back(feet); rows[y][x] = '.'; break;
                case 'T': turrets.push_back(feet); rows[y][x] = '.'; break;
                case 'D':
                    drones.push_back({x * TILE + TILE / 2, y * TILE + TILE / 2});
                    rows[y][x] = '.';
                    break;
                case 'b':
                case 's': decor.push_back({feet, c}); rows[y][x] = '.'; break;
                default: break;
            }
        }
    }
    return true;
}

bool Level::Solid(int cx, int cy) const
{
    if (cx < 0 || cx >= w) return true;
    if (cy < 0) return false;
    if (cy >= h) return true;
    char c = rows[cy][cx];
    return c == '#' || c == 'M' || c == '=' || c == 'C' || c == 'H' || c == '|';
}

bool Level::SolidAt(float x, float y) const
{
    return Solid((int)floorf(x / TILE), (int)floorf(y / TILE));
}

bool Level::RectSolid(Rectangle r) const
{
    int x0 = (int)floorf(r.x / TILE);
    int x1 = (int)floorf((r.x + r.width - 1) / TILE);
    int y0 = (int)floorf(r.y / TILE);
    int y1 = (int)floorf((r.y + r.height - 1) / TILE);
    for (int y = y0; y <= y1; y++)
        for (int x = x0; x <= x1; x++)
            if (Solid(x, y)) return true;
    return false;
}

void Level::DrawBackground(const Art& a, float camX) const
{
    const ThemeColors& t = THEMES[std::clamp(theme, 0, 4)];
    DrawTexture(a.bgSky, 0, 0, t.sky);
    DrawTexture(a.bgFar, (int)-(camX * 0.15f), 0, t.far);
    DrawTexture(a.bgMid, (int)-(camX * 0.35f), 0, t.mid);
    DrawRectangle(0, 0, (int)VW, (int)VH, t.overlay);
}

void Level::DrawTiles(const Art& a, float camX) const
{
    int x0 = std::max(0, (int)(camX / TILE) - 1);
    int x1 = std::min(w - 1, (int)((camX + VW) / TILE) + 1);
    Color tint = THEMES[std::clamp(theme, 0, 4)].tile;
    for (int y = 0; y < h; y++) {
        for (int x = x0; x <= x1; x++) {
            char c = rows[y][x];
            const Texture2D* tex = nullptr;
            if (c == '#') {
                bool top = !Solid(x, y - 1);
                if (theme == 0) tex = top ? &a.tileGrass : &a.tileDirt;
                else if (theme == 2) tex = &a.tileConcrete;
                else if (theme == 3) tex = top ? &a.tileConcrete : &a.tileDirt;
                else tex = &a.tileMetal;
            } else if (c == 'M') tex = &a.tileMetal;
            else if (c == '=') tex = theme == 3 ? &a.tileConcrete : &a.tileMetal;
            else if (c == 'C') tex = &a.tileCrate;
            else if (c == 'H') tex = &a.tileHazard;
            else if (c == '|') tex = &a.tilePipe;
            if (!tex) continue;
            DrawTexture(*tex, (int)(x * TILE), (int)(y * TILE), tint);
        }
    }
}

void Level::DrawDecor(const Art& a, float camX) const
{
    Color tint = THEMES[std::clamp(theme, 0, 4)].tile;
    for (const auto& d : decor) {
        float sx = d.first.x - camX;
        if (sx < -40 || sx > VW + 40) continue;
        if (d.second == 'b') DrawTexture(a.decoBarrel, (int)(d.first.x - 6), (int)(d.first.y - 20), tint);
        else if (d.second == 's') DrawTexture(a.decoSandbag, (int)(d.first.x - 13), (int)(d.first.y - 12), tint);
    }
}
