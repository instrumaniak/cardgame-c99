// src/render/menu_draw.c — HOME screen menu drawing implementation
#include "render/menu_draw.h"

#include "core/colors.h"
#include "core/constants.h"
#include "core/res_keys.h"
#include "core/sprite_rects.h"
#include "core/typography.h"
#include "raylib.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#define HERO_ART_MARGIN 8.0f
#define HIGHLIGHT_BORDER 3.0f
#define DROP_CARD_ART_MARGIN 10.0f
#define HEART_ICON_SIZE 12.0f

void drawMenuBar(const ResourceManager *res, float screenWidth, int gold) {
  DrawRectangleRec((Rectangle){0, 0, screenWidth, MENU_BAR_H}, COLOR_MENU_BG);

  // Gold indicator with heart icon (top-left)
  char goldText[32];
  snprintf(goldText, sizeof(goldText), "%d", gold);
  Vector2 goldSize = measureText(res, TEXT_STYLE_LABEL, goldText);
  float goldY = (MENU_BAR_H - goldSize.y) / 2.0f;
  float goldX = 16.0f;
  drawText(res, TEXT_STYLE_LABEL, goldText, goldX, goldY, COLOR_BODY_GOLD);

  // Heart icon next to gold
  if (resourceManagerHasTex(res, TEX_ICONS)) {
    Texture2D iconsTex = resourceManagerTex(res, TEX_ICONS);
    float heartX = goldX + goldSize.x + 4.0f;
    float heartY = (MENU_BAR_H - HEART_ICON_SIZE) / 2.0f;
    Rectangle dstRect = {heartX, heartY, HEART_ICON_SIZE, HEART_ICON_SIZE};
    DrawTexturePro(iconsTex, ICON_RECT_HEART, dstRect, (Vector2){0, 0}, 0.0f, WHITE);
  }

  // Language indicator (top-right)
  const char *langLabel = "EN FR";
  Vector2 langSize = measureText(res, TEXT_STYLE_LABEL, langLabel);
  float langX = screenWidth - langSize.x - 16.0f;
  float langY = (MENU_BAR_H - langSize.y) / 2.0f;
  drawText(res, TEXT_STYLE_LABEL, langLabel, langX, langY, COLOR_BODY_GOLD);
}

void drawHomeTitle(const ResourceManager *res, float screenWidth) {
  const char *title = "Drop the Volunteer";
  Vector2 titleSize = measureText(res, TEXT_STYLE_HOME_TITLE, title);
  float titleX = (screenWidth - titleSize.x) / 2.0f;
  float titleY = MENU_BAR_H + 20.0f;
  drawText(res, TEXT_STYLE_HOME_TITLE, title, titleX, titleY, COLOR_BODY_GOLD);

  const char *subtitle = "Into the Abyss";
  Vector2 subSize = measureText(res, TEXT_STYLE_LABEL, subtitle);
  float subX = (screenWidth - subSize.x) / 2.0f;
  float subY = titleY + titleSize.y + 4.0f;
  drawText(res, TEXT_STYLE_LABEL, subtitle, subX, subY, COLOR_DESCRIPTION_TEXT);
}

void drawDropCard(
  const ResourceManager *res,
  float pulseTime,
  float screenWidth,
  float y,
  const GameHero *selectedHero,
  bool isDragHover
) {
  float pulse = 1.0f - 0.1f * fabsf(sinf(pulseTime * 3.14159f / 1.5f));

  float dropW = DROP_CARD_W * pulse;
  float dropH = DROP_CARD_H * pulse;
  float dropX = (screenWidth - dropW) / 2.0f;
  float dropY = y + (DROP_CARD_H - dropH) / 2.0f;

  // Card background
  DrawRectangleRec((Rectangle){dropX, dropY, dropW, dropH}, COLOR_DARK_BG);

  if (selectedHero != NULL) {
    // Draw selected hero art in the drop slot
    if (resourceManagerHasTex(res, TEX_CARDS)) {
      Texture2D cardsTex = resourceManagerTex(res, TEX_CARDS);
      Rectangle srcRect = {
        (float)selectedHero->spriteX,
        (float)selectedHero->spriteY,
        (float)CARD_WIDTH,
        (float)CARD_HEIGHT
      };

      float spriteW = dropW - DROP_CARD_ART_MARGIN * 2;
      float spriteH = dropH - DROP_CARD_ART_MARGIN * 2;
      float spriteX = dropX + DROP_CARD_ART_MARGIN;
      float spriteY = dropY + DROP_CARD_ART_MARGIN;

      Rectangle dstRect = {spriteX, spriteY, spriteW, spriteH};
      DrawTexturePro(cardsTex, srcRect, dstRect, (Vector2){0, 0}, 0.0f, WHITE);
    }

    // Hero-frame overlay
    if (resourceManagerHasTex(res, TEX_HERO_FRAME)) {
      Texture2D frameTex = resourceManagerTex(res, TEX_HERO_FRAME);
      Rectangle srcRect = {0, 0, (float)frameTex.width, (float)frameTex.height};
      Rectangle dstRect = {dropX, dropY, dropW, dropH};
      DrawTexturePro(frameTex, srcRect, dstRect, (Vector2){0, 0}, 0.0f, WHITE);
    }

    // Hero name at bottom of drop card
    Vector2 nameSize = measureText(res, TEXT_STYLE_LABEL, selectedHero->name);
    float nameX = dropX + (dropW - nameSize.x) / 2.0f;
    float nameY = dropY + dropH - 18.0f;
    drawTextOutlined(res, TEXT_STYLE_LABEL, selectedHero->name, nameX, nameY, WHITE, BLACK, 1.0f);
  } else {
    // Placeholder: corner brackets texture
    if (resourceManagerHasTex(res, TEX_CARD_BG_DECO_DARK)) {
      Texture2D decoTex = resourceManagerTex(res, TEX_CARD_BG_DECO_DARK);
      Rectangle srcRect = {0, 0, (float)decoTex.width, (float)decoTex.height};
      Rectangle dstRect = {dropX, dropY, dropW, dropH};
      DrawTexturePro(decoTex, srcRect, dstRect, (Vector2){0, 0}, 0.0f, WHITE);
    }
  }

  // Drag-hover highlight (orange overlay, drawn last so it stays visible)
  if (isDragHover) {
    DrawRectangleRec((Rectangle){dropX, dropY, dropW, dropH}, Fade(COLOR_DROP_HIGHLIGHT, 0.35f));
  }
}

void drawHeroGrid(
  const ResourceManager *res,
  const HeroArray *heroes,
  const Account *account,
  float screenWidth,
  float y,
  int selectedIndex,
  int draggedIndex
) {
  (void)account;

  float totalW = HERO_GRID_COLS * HOME_HERO_CARD_W + (HERO_GRID_COLS - 1) * HERO_GRID_GAP;
  float startX = (screenWidth - totalW) / 2.0f;

  for (int i = 0; i < HERO_GRID_ROWS * HERO_GRID_COLS; ++i) {
    if (i >= heroes->count) {
      break;
    }

    const GameHero *hero = &heroes->items[i];
    int col = i % HERO_GRID_COLS;
    int row = i / HERO_GRID_COLS;

    float cardX = startX + col * (HOME_HERO_CARD_W + HERO_GRID_GAP);
    float cardY = y + row * (HOME_HERO_CARD_H + HERO_GRID_GAP);

    bool isLocked = hero->locked;
    bool isSelected = (i == selectedIndex);
    bool isDragged = (i == draggedIndex);

    if (isDragged) {
      continue;
    }

    // Card background (rounded corners)
    Color bgColor = isLocked    ? COLOR_DARK_BG
                    : isDragged ? Fade(COLOR_CARD_FRONT, 0.5f)
                                : COLOR_CARD_FRONT;
    DrawRectangleRounded(
      (Rectangle){cardX, cardY, HOME_HERO_CARD_W, HOME_HERO_CARD_H},
      CARD_ROUNDNESS,
      CARD_SEGMENTS,
      bgColor
    );

    // Hero sprite from cards.png (clipped to card bounds)
    if (resourceManagerHasTex(res, TEX_CARDS)) {
      Texture2D cardsTex = resourceManagerTex(res, TEX_CARDS);
      Rectangle srcRect = {
        (float)hero->spriteX, (float)hero->spriteY, (float)CARD_WIDTH, (float)CARD_HEIGHT
      };

      // Look up per-hero sprite offset
      HeroSpriteOffset offset = HERO_SPRITE_DEFAULT;
      for (int h = 0; h < HERO_SPRITE_OFFSET_COUNT; ++h) {
        if (strcmp(HERO_SPRITE_OFFSETS[h].slug, hero->slug) == 0) {
          offset = HERO_SPRITE_OFFSETS[h].offset;
          break;
        }
      }

      float spriteW = HOME_HERO_CARD_W * offset.scale;
      float spriteH = HOME_HERO_CARD_H * offset.scale;
      float spriteX = cardX + (HOME_HERO_CARD_W - spriteW) / 2.0f + offset.xPct * HOME_HERO_CARD_W;
      float spriteY = cardY + (HOME_HERO_CARD_H - spriteH) / 2.0f + offset.yPct * HOME_HERO_CARD_H;

      Rectangle dstRect = {spriteX, spriteY, spriteW, spriteH};
      Color tint = isDragged ? Fade(WHITE, 0.4f) : WHITE;

      // Clip hero sprite to card bounds
      BeginScissorMode((int)cardX, (int)cardY, (int)HOME_HERO_CARD_W, (int)HOME_HERO_CARD_H);
      DrawTexturePro(cardsTex, srcRect, dstRect, (Vector2){0, 0}, 0.0f, tint);
      EndScissorMode();
    }

    // Health display on selected card (top-left, drawn AFTER sprite so it's visible)
    if (isSelected && !isLocked && !isDragged) {
      float healthX = cardX + 6.0f;
      float healthY = cardY + 6.0f;

      // Heart icon first (left side)
      if (resourceManagerHasTex(res, TEX_ICONS)) {
        Texture2D iconsTex = resourceManagerTex(res, TEX_ICONS);
        Rectangle dstRect = {healthX, healthY, HEART_ICON_SIZE, HEART_ICON_SIZE};
        DrawTexturePro(iconsTex, ICON_RECT_HEART, dstRect, (Vector2){0, 0}, 0.0f, WHITE);
      }

      // Health text after heart icon
      char healthText[32];
      snprintf(healthText, sizeof(healthText), "%d/%d", hero->lifeMax, hero->lifeMax);
      float textX = healthX + HEART_ICON_SIZE + 2.0f;
      drawTextOutlined(res, TEXT_STYLE_LABEL, healthText, textX, healthY, WHITE, BLACK, 1.0f);
    }

    // Hero name at bottom
    Vector2 nameSize = measureText(res, TEXT_STYLE_LABEL, hero->name);
    float nameX = cardX + (HOME_HERO_CARD_W - nameSize.x) / 2.0f;
    float nameY = cardY + HOME_HERO_CARD_H - 18.0f;
    drawTextOutlined(res, TEXT_STYLE_LABEL, hero->name, nameX, nameY, WHITE, BLACK, 1.0f);

    // Locked overlay
    if (isLocked) {
      DrawRectangleRounded(
        (Rectangle){cardX, cardY, HOME_HERO_CARD_W, HOME_HERO_CARD_H},
        CARD_ROUNDNESS,
        CARD_SEGMENTS,
        COLOR_UNLOCK_OVERLAY
      );

      // "Unlock" text centered
      const char *lockText = "Unlock";
      Vector2 lockSize = measureText(res, TEXT_STYLE_LABEL, lockText);
      float lockX = cardX + (HOME_HERO_CARD_W - lockSize.x) / 2.0f;
      float lockY = cardY + (HOME_HERO_CARD_H - lockSize.y) / 2.0f - 10.0f;
      drawTextOutlined(res, TEXT_STYLE_LABEL, lockText, lockX, lockY, WHITE, BLACK, 1.0f);

      // Cost text with heart icon below
      char costText[32];
      snprintf(costText, sizeof(costText), "%d", hero->cost);
      Vector2 costSize = measureText(res, TEXT_STYLE_LABEL, costText);
      float costX = cardX + (HOME_HERO_CARD_W - costSize.x - HEART_ICON_SIZE - 4.0f) / 2.0f;
      float costY = lockY + 16.0f;
      drawTextOutlined(res, TEXT_STYLE_LABEL, costText, costX, costY, COLOR_BODY_GOLD, BLACK, 1.0f);

      // Heart icon next to cost
      if (resourceManagerHasTex(res, TEX_ICONS)) {
        Texture2D iconsTex = resourceManagerTex(res, TEX_ICONS);
        float heartX = costX + costSize.x + 4.0f;
        float heartY = costY;
        Rectangle dstRect = {heartX, heartY, HEART_ICON_SIZE, HEART_ICON_SIZE};
        DrawTexturePro(iconsTex, ICON_RECT_HEART, dstRect, (Vector2){0, 0}, 0.0f, WHITE);
      }
    }

    // Selected highlight border
    if (isSelected && !isLocked && !isDragged) {
      DrawRectangleLinesEx(
        (Rectangle){
          cardX - HIGHLIGHT_BORDER,
          cardY - HIGHLIGHT_BORDER,
          HOME_HERO_CARD_W + HIGHLIGHT_BORDER * 2,
          HOME_HERO_CARD_H + HIGHLIGHT_BORDER * 2
        },
        HIGHLIGHT_BORDER,
        COLOR_BODY_GOLD
      );
    }
  }
}

void drawStartButton(const ResourceManager *res, const Button *btn) {
  Color bg = btn->hovered ? COLOR_BODY_GOLD : COLOR_BUTTON_GOLD;
  DrawRectangleRec(btn->bounds, bg);

  Vector2 textSize = measureText(res, TEXT_STYLE_HEADING, btn->text);
  float textX = btn->bounds.x + (btn->bounds.width - textSize.x) / 2.0f;
  float textY = btn->bounds.y + (btn->bounds.height - textSize.y) / 2.0f;
  drawText(res, TEXT_STYLE_HEADING, btn->text, textX, textY, COLOR_BUTTON_TEXT);
}

void drawDraggedHero(const ResourceManager *res, const GameHero *hero, Vector2 position) {
  float scale = HERO_DRAG_SCALE;
  float cardW = HOME_HERO_CARD_W;
  float cardH = HOME_HERO_CARD_H;
  float drawW = cardW * scale;
  float drawH = cardH * scale;
  float drawX = position.x - drawW / 2.0f;
  float drawY = position.y - drawH / 2.0f;

  // Drop shadow
  DrawRectangleRec((Rectangle){drawX + 8.0f, drawY + 8.0f, drawW, drawH}, Fade(BLACK, 0.3f));

  // Card background
  DrawRectangleRec((Rectangle){drawX, drawY, drawW, drawH}, COLOR_CARD_FRONT);

  // Hero sprite from cards.png
  if (resourceManagerHasTex(res, TEX_CARDS)) {
    Texture2D cardsTex = resourceManagerTex(res, TEX_CARDS);
    Rectangle srcRect = {
      (float)hero->spriteX, (float)hero->spriteY, (float)CARD_WIDTH, (float)CARD_HEIGHT
    };

    float margin = HERO_ART_MARGIN;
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
    DrawTexturePro(cardsTex, srcRect, dstRect, (Vector2){0, 0}, 0.0f, WHITE);
  }

  // Hero-frame overlay
  if (resourceManagerHasTex(res, TEX_HERO_FRAME)) {
    Texture2D frameTex = resourceManagerTex(res, TEX_HERO_FRAME);
    Rectangle srcRect = {0, 0, (float)frameTex.width, (float)frameTex.height};
    Rectangle dstRect = {drawX, drawY, drawW, drawH};
    DrawTexturePro(frameTex, srcRect, dstRect, (Vector2){0, 0}, 0.0f, WHITE);
  }
}