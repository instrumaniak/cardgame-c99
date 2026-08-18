// src/render/hero_panel.h — Hero panel drawing (left side of game screen)
#ifndef CARDGAME_RENDER_HERO_PANEL_H
#define CARDGAME_RENDER_HERO_PANEL_H

#include "core/resource.h"
#include "core/types.h"

void drawHeroPanel(
  const ResourceManager *res, const PlayerState *player, const GameHero *hero, float x, float y
);

#endif // CARDGAME_RENDER_HERO_PANEL_H