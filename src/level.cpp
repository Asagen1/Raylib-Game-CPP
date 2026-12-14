#include "level.hpp"
#include "art.hpp"
#include "game.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>

bool Level::Load(const char* path)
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

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            char c = rows[y][x];
            Vector2 feet = {x * TILE + TILE / 2, (y + 1) * TILE};
            switch (c) {
                case 'P': spawn = feet; rows[y][x] = '.'; break;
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
    return c == '#' || c == 'M' || c == '=' || c == 'C';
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
    DrawTexture(a.bgSky, 0, 0, WHITE);
    DrawTexture(a.bgFar, (int)-(camX * 0.15f), 0, WHITE);
    DrawTexture(a.bgMid, (int)-(camX * 0.35f), 0, WHITE);
}

void Level::DrawTiles(const Art& a, float camX) const
{
    int x0 = std::max(0, (int)(camX / TILE) - 1);
    int x1 = std::min(w - 1, (int)((camX + VW) / TILE) + 1);
    for (int y = 0; y < h; y++) {
        for (int x = x0; x <= x1; x++) {
            char c = rows[y][x];
            const Texture2D* tex = nullptr;
            if (c == '#') tex = Solid(x, y - 1) ? &a.tileDirt : &a.tileGrass;
            else if (c == 'M' || c == '=') tex = &a.tileMetal;
            else if (c == 'C') tex = &a.tileCrate;
            if (!tex) continue;
            DrawTexture(*tex, (int)(x * TILE), (int)(y * TILE), WHITE);
        }
    }
}

void Level::DrawDecor(const Art& a, float camX) const
{
    for (const auto& d : decor) {
        float sx = d.first.x - camX;
        if (sx < -40 || sx > VW + 40) continue;
        if (d.second == 'b') DrawTexture(a.decoBarrel, (int)(d.first.x - 6), (int)(d.first.y - 20), WHITE);
        else if (d.second == 's') DrawTexture(a.decoSandbag, (int)(d.first.x - 13), (int)(d.first.y - 12), WHITE);
    }
}
