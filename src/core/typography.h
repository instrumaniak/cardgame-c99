// src/core/typography.h — Centralized typography system with typed text styles
#ifndef CARDGAME_CORE_TYPOGRAPHY_H
#define CARDGAME_CORE_TYPOGRAPHY_H

#include "raylib.h"

#include "core/resource.h"

typedef enum {
  TEXT_STYLE_TITLE = 0,  // PearSoda 64px — end-game titles
  TEXT_STYLE_HOME_TITLE, // PearSoda 32px — home screen title
  TEXT_STYLE_HEADING,    // Zepto 24px — subtitles, section headers
  TEXT_STYLE_BODY,       // Zepto 16px — default text
  TEXT_STYLE_CARD_STAT,  // PearSoda 32px — card values, hero stats
  TEXT_STYLE_LABEL,      // Zepto 12px — small UI text
} TextStyle;

void drawText(
  const ResourceManager *res, TextStyle style, const char *text, float x, float y, Color color
);

void drawTextOutlined(
  const ResourceManager *res,
  TextStyle style,
  const char *text,
  float x,
  float y,
  Color fillColor,
  Color outlineColor,
  float outlineThickness
);

Vector2 measureText(const ResourceManager *res, TextStyle style, const char *text);

#endif // CARDGAME_CORE_TYPOGRAPHY_H