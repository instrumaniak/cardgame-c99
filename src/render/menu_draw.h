// src/render/menu_draw.h — HOME screen menu drawing (title, hero grid, start button, gold)
#ifndef CARDGAME_RENDER_MENU_DRAW_H
#define CARDGAME_RENDER_MENU_DRAW_H

#include "core/resource.h"
#include "core/types.h"

#include <stdbool.h>

void drawMenuBar(const ResourceManager *res, float screenWidth, int gold);

void drawHomeTitle(const ResourceManager *res, float screenWidth);

void drawDropCard(
  const ResourceManager *res,
  float pulseTime,
  float screenWidth,
  float y,
  const GameHero *selectedHero,
  bool isDragHover
);

void drawHeroGrid(
  const ResourceManager *res,
  const HeroArray *heroes,
  const Account *account,
  float screenWidth,
  float y,
  int selectedIndex,
  int draggedIndex
);

void drawStartButton(const ResourceManager *res, const Button *btn);

void drawDraggedHero(const ResourceManager *res, const GameHero *hero, Vector2 position);

#endif // CARDGAME_RENDER_MENU_DRAW_H