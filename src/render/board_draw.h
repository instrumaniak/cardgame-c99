// src/render/board_draw.h — Board grid drawing with fog behavior
#ifndef CARDGAME_RENDER_BOARD_DRAW_H
#define CARDGAME_RENDER_BOARD_DRAW_H

#include "core/resource.h"
#include "core/types.h"

#include <stdbool.h>

void drawBoard(
  const ResourceManager *res,
  const Board *board,
  int currentRow,
  float x,
  float y,
  const CardArray *items,
  int hoveredCol,
  bool hoverValid
);

#endif // CARDGAME_RENDER_BOARD_DRAW_H