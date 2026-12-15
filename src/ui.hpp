#pragma once
#include "raylib.h"

struct Art;

int TextW(const char* s, int scale);
void Text(const Art& a, const char* s, float x, float y, float scale, Color c);
void TextShadow(const Art& a, const char* s, float x, float y, int scale, Color c);
void Panel(float x, float y, float w, float h);
void BevelFrame(int x, int y, int w, int h, Color fill);
void Sprite(const Texture2D& t, float x, float y, bool flip, Color tint, float scale = 1);
