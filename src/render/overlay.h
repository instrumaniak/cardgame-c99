// src/render/overlay.h — Win/Lose overlay drawing
#ifndef CARDGAME_RENDER_OVERLAY_H
#define CARDGAME_RENDER_OVERLAY_H

#include "core/resource.h"
#include "core/types.h"

void drawWinOverlay(
  const ResourceManager *res,
  const char *heroName,
  int goldEarned,
  int totalGold,
  int score,
  Button *primaryBtn,
  Button *mainMenuBtn,
  float screenWidth,
  float screenHeight
);

void drawLoseOverlay(
  const ResourceManager *res,
  const char *heroName,
  int goldEarned,
  int totalGold,
  int score,
  Button *primaryBtn,
  Button *mainMenuBtn,
  float screenWidth,
  float screenHeight
);

#endif // CARDGAME_RENDER_OVERLAY_H