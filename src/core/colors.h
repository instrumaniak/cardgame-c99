// src/core/colors.h — Named color constants for UI and rendering
#ifndef CARDGAME_CORE_COLORS_H
#define CARDGAME_CORE_COLORS_H

#include "raylib.h"

// Card type background colors (from specs/game/02-card-types.md)
static const Color COLOR_MONSTER_BG = {83, 66, 141, 255};  // #53428d
static const Color COLOR_HEAL_BG = {217, 71, 67, 255};     // #d94743
static const Color COLOR_SHIELD_BG = {97, 97, 97, 255};    // #616161
static const Color COLOR_GOLD_BG = {210, 185, 149, 255};   // #d2b995 — unified gold
static const Color COLOR_DARK_BG = {30, 30, 40, 255};      // Item/Drop/Biome + card-back
static const Color COLOR_PLACE_BG = {243, 209, 159, 255};  // #f3d19f
static const Color COLOR_END_CARD_BG = {255, 215, 0, 255}; // gold glow

// UI palette (original web build)
static const Color COLOR_MENU_BG = {39, 38, 32, 255};            // #272620 — menu bar
static const Color COLOR_HOME_BG = {43, 42, 36, 255};            // #2b2a24 — home background
static const Color COLOR_BODY_GOLD = {210, 185, 149, 255};       // #d2b995 — primary gold
static const Color COLOR_BUTTON_GOLD = {180, 158, 126, 255};     // #b49e7e — button default
static const Color COLOR_BUTTON_TEXT = {43, 42, 36, 255};        // #2b2a24 — button text
static const Color COLOR_CARD_FRONT = {244, 227, 203, 255};      // #f4e3cb — card cream
static const Color COLOR_UNLOCK_OVERLAY = {43, 42, 36, 191};     // rgba(43,42,36,0.75)
static const Color COLOR_DESCRIPTION_TEXT = {129, 112, 86, 255}; // #817056
static const Color COLOR_DEFEAT_RED = {200, 60, 60, 255};        // #c83c3c — defeat title
static const Color COLOR_DROP_HIGHLIGHT = {232, 143, 40, 255};   // #e88f28 — drop target overlay

#endif // CARDGAME_CORE_COLORS_H