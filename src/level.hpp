#pragma once
#include "raylib.h"
#include <string>
#include <utility>
#include <vector>

struct Art;

struct Level {
    int w = 0, h = 0, theme = 0;
    std::vector<std::string> rows;
    std::vector<Vector2> grunts, turrets, drones;
    std::vector<std::pair<Vector2, char>> decor;
    std::vector<Vector2> checkpoints;
    std::vector<Vector2> bossTriggers;
    Vector2 spawn{};
    Vector2 exitPos{};
    bool hasExit = false;

    bool Load(const char* path, int actTheme);
    bool Solid(int cx, int cy) const;
    bool SolidAt(float x, float y) const;
    bool HazardAt(float x, float y) const;
    bool RectSolid(Rectangle r) const;

    void DrawBackground(const Art& a, float camX) const;
    void DrawTiles(const Art& a, float camX) const;
    void DrawDecor(const Art& a, float camX) const;
};
