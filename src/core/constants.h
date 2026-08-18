// src/core/constants.h — immutable game-wide compile-time constants
#ifndef CARDGAME_CORE_CONSTANTS_H
#define CARDGAME_CORE_CONSTANTS_H

// Display
#define DESIGN_WIDTH 960
#define DESIGN_HEIGHT 540
#define INITIAL_WINDOW_WIDTH 1280
#define INITIAL_WINDOW_HEIGHT 720
#define TARGET_FPS 60

// Board layout (virtual pixels)
#define CARD_WIDTH 80
#define CARD_HEIGHT 112
#define ROW_HEIGHT 120
#define SLOTS_PER_ROW 3
#define CARD_ROUNDNESS 0.08f
#define CARD_SEGMENTS 4

// Hero grid layout — home screen (virtual pixels)
#define HOME_HERO_CARD_W 128.0f
#define HOME_HERO_CARD_H 168.0f
#define HERO_GRID_GAP 12.0f
#define HERO_GRID_COLS 4
#define HERO_GRID_ROWS 2

// Drop card (virtual pixels)
#define DROP_CARD_W 144.0f
#define DROP_CARD_H 184.0f

// Menu bar
#define MENU_BAR_H 40.0f

// Hero grid layout — in-game hero panel (virtual pixels)
#define HERO_CARD_W 80.0f
#define HERO_CARD_H 112.0f
#define HERO_GRID_Y 120.0f

// Hero drag-and-drop
#define HERO_DRAG_SCALE 1.25f

// Hero sprite offsets within card (percentage of card dimensions)
typedef struct {
  float xPct;  // horizontal offset as fraction of card width
  float yPct;  // vertical offset as fraction of card height
  float scale; // sprite scale factor
} HeroSpriteOffset;

typedef struct {
  const char *slug;
  HeroSpriteOffset offset;
} HeroSpriteEntry;

#define HERO_SPRITE_OFFSET_COUNT 8

// Default offset for heroes without specific positioning
static const HeroSpriteOffset HERO_SPRITE_DEFAULT = {0.0f, 0.0f, 1.0f};

// Per-hero sprite offsets (slug -> offset)
static const HeroSpriteEntry HERO_SPRITE_OFFSETS[HERO_SPRITE_OFFSET_COUNT] = {
  {"headless-knight", {-0.05f, -0.15f, 1.0f}},
  {"thief", {-0.15f, -0.10f, 1.0f}},
  {"harpy", {-0.15f, -0.10f, 1.0f}},
  {"warrior", {-0.20f, -0.12f, 1.0f}},
  {"dark-knight", {-0.30f, -0.22f, 1.0f}},
  {"mage", {-0.25f, -0.18f, 1.0f}},
  {"spirit", {-0.28f, -0.22f, 1.0f}},
  {"anubis", {-0.28f, -0.15f, 1.0f}},
};

#endif // CARDGAME_CORE_CONSTANTS_H