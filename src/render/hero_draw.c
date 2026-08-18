// src/render/hero_draw.c — Hero card drawing on the game board
#include "render/hero_draw.h"

#include "core/colors.h"
#include "core/constants.h"
#include "core/res_keys.h"
#include "raylib.h"

void drawHeroOnBoard(
  const ResourceManager *res,
  const GameHero *hero,
  float x,
  float y,
  float scale,
  bool isReady,
  bool isDragging
) {
  float cardW = (float)CARD_WIDTH;
  float cardH = (float)CARD_HEIGHT;
  float drawW = cardW * scale;
  float drawH = cardH * scale;
  float drawX = x - drawW / 2.0f;
  float drawY = y - drawH / 2.0f;

  Color tint = WHITE;

  // Green glow when ready (idle, waiting for drag)
  if (isReady) {
    Color glowColor = Fade(COLOR_GOLD_BG, 0.4f);
    DrawRectangleRec(
      (Rectangle){drawX - 4.0f, drawY - 4.0f, drawW + 8.0f, drawH + 8.0f}, glowColor
    );
  }

  // Shadow when dragging
  if (isDragging) {
    Color shadow = {0, 0, 0, 120};
    DrawRectangleRec((Rectangle){drawX + 8.0f, drawY + 8.0f, drawW, drawH}, shadow);
  }

  // Card background
  DrawRectangleRec((Rectangle){drawX, drawY, drawW, drawH}, COLOR_CARD_FRONT);

  // Hero sprite from cards.png atlas
  if (resourceManagerHasTex(res, TEX_CARDS)) {
    Texture2D cardsTex = resourceManagerTex(res, TEX_CARDS);
    Rectangle srcRect = {
      (float)hero->spriteX, (float)hero->spriteY, (float)CARD_WIDTH, (float)CARD_HEIGHT
    };
    float margin = 8.0f;
    float spriteAreaW = drawW - margin * 2;
    float spriteAreaH = drawH - margin * 2;
    float spriteScale = spriteAreaW / (float)CARD_WIDTH;
    if (spriteAreaH / (float)CARD_HEIGHT < spriteScale) {
      spriteScale = spriteAreaH / (float)CARD_HEIGHT;
    }
    float sprW = (float)CARD_WIDTH * spriteScale;
    float sprH = (float)CARD_HEIGHT * spriteScale;
    float sprX = drawX + (drawW - sprW) / 2.0f;
    float sprY = drawY + (drawH - sprH) / 2.0f;

    Rectangle dstRect = {sprX, sprY, sprW, sprH};
    DrawTexturePro(cardsTex, srcRect, dstRect, (Vector2){0, 0}, 0.0f, tint);
  }

  // Hero-frame overlay
  if (resourceManagerHasTex(res, TEX_HERO_FRAME)) {
    Texture2D frameTex = resourceManagerTex(res, TEX_HERO_FRAME);
    Rectangle srcRect = {0, 0, (float)frameTex.width, (float)frameTex.height};
    Rectangle dstRect = {drawX, drawY, drawW, drawH};
    DrawTexturePro(frameTex, srcRect, dstRect, (Vector2){0, 0}, 0.0f, tint);
  }
}