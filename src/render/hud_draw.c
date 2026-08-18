// src/render/hud_draw.c — HUD drawing implementation
#include "render/hud_draw.h"

#include "core/colors.h"
#include "core/components.h"
#include "core/constants.h"
#include "core/typography.h"
#include "raylib.h"

#include <math.h>
#include <stdio.h>

#define HUD_PADDING 16.0f
#define SCREEN_SHAKE_INTENSITY 4.0f

void drawHud(
  const ResourceManager *res, int level, int goldEarned, const VisualEffectArray *effects
) {
  float shakeX = 0.0f;
  float shakeY = 0.0f;

  for (int i = 0; i < effects->count; ++i) {
    const VisualEffect *effect = &effects->items[i];
    if (effect->type == EFFECT_TYPE_SCREEN_SHAKE && animStateIsActive(&effect->anim)) {
      float intensity = SCREEN_SHAKE_INTENSITY * (1.0f - animStateValue(&effect->anim));
      int minVal = (int)roundf(-intensity);
      int maxVal = (int)roundf(intensity);
      shakeX = (float)GetRandomValue(minVal, maxVal);
      shakeY = (float)GetRandomValue(minVal, maxVal);
      break;
    }
  }

  float levelX = HUD_PADDING + shakeX;
  float levelY = HUD_PADDING + shakeY;

  char levelText[32];
  snprintf(levelText, sizeof(levelText), "Level %d", level);
  drawText(res, TEXT_STYLE_HEADING, levelText, levelX, levelY, WHITE);

  char goldText[32];
  snprintf(goldText, sizeof(goldText), "%d G", goldEarned);
  Vector2 goldSize = measureText(res, TEXT_STYLE_BODY, goldText);
  float goldX = (float)DESIGN_WIDTH - goldSize.x - HUD_PADDING + shakeX;
  float goldY = HUD_PADDING + shakeY;
  drawText(res, TEXT_STYLE_BODY, goldText, goldX, goldY, COLOR_BODY_GOLD);
}