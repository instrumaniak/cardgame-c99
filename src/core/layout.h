// src/core/layout.h — Letterbox scaling from 960x540 design resolution
#ifndef CARDGAME_CORE_LAYOUT_H
#define CARDGAME_CORE_LAYOUT_H

#include "core/constants.h"
#include "raylib.h"

typedef struct Layout {
  RenderTexture renderTexture;
  Rectangle dstRect;
  float scaleX;
  float scaleY;
} Layout;

void layoutInit(Layout *layout);
void layoutCompute(Layout *layout, int windowWidth, int windowHeight);
Vector2 layoutVirtualToScreen(const Layout *layout, Vector2 virt);
Vector2 layoutScreenToVirtual(const Layout *layout, Vector2 screen);

#endif // CARDGAME_CORE_LAYOUT_H