// src/core/typography.c — Typography system implementation
#include "core/typography.h"

#include "core/res_keys.h"
#include "core/resource.h"
#include "raylib.h"

typedef struct {
  const char *fontKey;
  float fontSize;
} StyleDef;

static StyleDef getStyleDef(TextStyle style) {
  switch (style) {
  case TEXT_STYLE_TITLE:
    return (StyleDef){FNT_PEAR_SODA, 64.0f};
  case TEXT_STYLE_HOME_TITLE:
    return (StyleDef){FNT_PEAR_SODA, 32.0f};
  case TEXT_STYLE_HEADING:
    return (StyleDef){FNT_ZEPTO, 24.0f};
  case TEXT_STYLE_BODY:
    return (StyleDef){FNT_ZEPTO, 16.0f};
  case TEXT_STYLE_CARD_STAT:
    return (StyleDef){FNT_PEAR_SODA, 32.0f};
  case TEXT_STYLE_LABEL:
    return (StyleDef){FNT_ZEPTO, 12.0f};
  }
  return (StyleDef){FNT_ZEPTO, 16.0f};
}

void drawText(
  const ResourceManager *res, TextStyle style, const char *text, float x, float y, Color color
) {
  StyleDef def = getStyleDef(style);
  if (!resourceManagerHasFnt(res, def.fontKey)) {
    return;
  }
  Font font = resourceManagerFnt(res, def.fontKey);
  DrawTextEx(font, text, (Vector2){x, y}, def.fontSize, 0.0f, color);
}

void drawTextOutlined(
  const ResourceManager *res,
  TextStyle style,
  const char *text,
  float x,
  float y,
  Color fillColor,
  Color outlineColor,
  float outlineThickness
) {
  StyleDef def = getStyleDef(style);
  if (!resourceManagerHasFnt(res, def.fontKey)) {
    return;
  }
  Font font = resourceManagerFnt(res, def.fontKey);

  // 8-directional outline
  for (int dy = -1; dy <= 1; ++dy) {
    for (int dx = -1; dx <= 1; ++dx) {
      if (dx == 0 && dy == 0) {
        continue;
      }
      DrawTextEx(
        font,
        text,
        (Vector2){x + dx * outlineThickness, y + dy * outlineThickness},
        def.fontSize,
        0.0f,
        outlineColor
      );
    }
  }

  // Fill text on top
  DrawTextEx(font, text, (Vector2){x, y}, def.fontSize, 0.0f, fillColor);
}

Vector2 measureText(const ResourceManager *res, TextStyle style, const char *text) {
  StyleDef def = getStyleDef(style);
  if (!resourceManagerHasFnt(res, def.fontKey)) {
    return (Vector2){0.0f, 0.0f};
  }
  Font font = resourceManagerFnt(res, def.fontKey);
  return MeasureTextEx(font, text, def.fontSize, 0.0f);
}