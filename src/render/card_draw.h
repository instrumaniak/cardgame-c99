// src/render/card_draw.h — Card face-up and face-down drawing functions
#ifndef CARDGAME_RENDER_CARD_DRAW_H
#define CARDGAME_RENDER_CARD_DRAW_H

#include "core/resource.h"
#include "core/types.h"

#include <stdbool.h>

void drawCard(
  const ResourceManager *res,
  const GameCard *card,
  float x,
  float y,
  float w,
  float h,
  bool revealed,
  float opacity
);
void drawCardBack(const ResourceManager *res, float x, float y, float w, float h);

#endif // CARDGAME_RENDER_CARD_DRAW_H