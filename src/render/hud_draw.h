// src/render/hud_draw.h — HUD drawing (level indicator, gold earned, screen shake)
#ifndef CARDGAME_RENDER_HUD_DRAW_H
#define CARDGAME_RENDER_HUD_DRAW_H

#include "core/resource.h"
#include "core/types.h"

void drawHud(
  const ResourceManager *res, int level, int goldEarned, const VisualEffectArray *effects
);

#endif // CARDGAME_RENDER_HUD_DRAW_H