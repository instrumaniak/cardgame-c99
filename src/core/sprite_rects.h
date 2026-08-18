// src/core/sprite_rects.h — Named sprite source rects for sprite sheets
#ifndef CARDGAME_CORE_SPRITE_RECTS_H
#define CARDGAME_CORE_SPRITE_RECTS_H

#include "raylib.h"

// icons.png — 80x32, 4 columns x 2 rows, 16x16 each
static const Rectangle ICON_RECT_SHIELD = {0.0f, 0.0f, 16.0f, 16.0f};
static const Rectangle ICON_RECT_SKULL = {16.0f, 0.0f, 16.0f, 16.0f};
static const Rectangle ICON_RECT_HEART = {32.0f, 0.0f, 16.0f, 16.0f};
static const Rectangle ICON_RECT_SCROLL = {48.0f, 0.0f, 16.0f, 16.0f};
static const Rectangle ICON_RECT_ARROW_UP = {0.0f, 16.0f, 16.0f, 16.0f};
static const Rectangle ICON_RECT_ARROW_DOWN = {16.0f, 16.0f, 16.0f, 16.0f};
static const Rectangle ICON_RECT_SWORD = {32.0f, 16.0f, 16.0f, 16.0f};
static const Rectangle ICON_RECT_BOOT = {48.0f, 16.0f, 16.0f, 16.0f};

#endif // CARDGAME_CORE_SPRITE_RECTS_H