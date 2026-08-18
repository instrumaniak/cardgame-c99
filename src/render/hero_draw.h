// src/render/hero_draw.h — Hero card drawing on the game board
#ifndef CARDGAME_RENDER_HERO_DRAW_H
#define CARDGAME_RENDER_HERO_DRAW_H

#include "core/resource.h"
#include "core/types.h"

#include <stdbool.h>

void drawHeroOnBoard(
  const ResourceManager *res,
  const GameHero *hero,
  float x,
  float y,
  float scale,
  bool isReady,
  bool isDragging
);

#endif // CARDGAME_RENDER_HERO_DRAW_H