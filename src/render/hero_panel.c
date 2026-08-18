// src/render/hero_panel.c — Hero panel drawing (left side of game screen)
#include "render/hero_panel.h"

#include "core/colors.h"
#include "core/constants.h"
#include "core/res_keys.h"
#include "core/typography.h"
#include "raylib.h"

#include <stdio.h>

#define PANEL_WIDTH 260.0f
#define HERO_ART_X_OFFSET 90.0f
#define HERO_ART_Y_OFFSET 10.0f
#define HEALTH_BAR_WIDTH 200.0f
#define HEALTH_BAR_HEIGHT 16.0f
#define SHIELD_BAR_HEIGHT 12.0f
#define ITEM_SIZE 32.0f
#define ITEM_GAP 4.0f
#define SECTION_GAP 12.0f

#define HEALTH_GREEN (Color){76, 175, 80, 255}
#define HEALTH_YELLOW (Color){255, 193, 7, 255}
#define HEALTH_RED (Color){244, 67, 54, 255}
#define BAR_BG (Color){50, 50, 60, 255}
#define SHIELD_BLUE (Color){66, 165, 245, 255}

static Color healthBarColor(float ratio) {
  if (ratio > 0.6f) {
    return HEALTH_GREEN;
  }
  if (ratio > 0.3f) {
    return HEALTH_YELLOW;
  }
  return HEALTH_RED;
}

void drawHeroPanel(
  const ResourceManager *res, const PlayerState *player, const GameHero *hero, float x, float y
) {
  // Panel background
  DrawRectangleRec((Rectangle){x, y, PANEL_WIDTH, DESIGN_HEIGHT - y}, COLOR_DARK_BG);

  float cursorY = y + HERO_ART_Y_OFFSET;

  // Hero card art
  if (resourceManagerHasTex(res, TEX_CARDS)) {
    Texture2D cardsTex = resourceManagerTex(res, TEX_CARDS);
    Rectangle srcRect = {
      (float)hero->spriteX, (float)hero->spriteY, (float)CARD_WIDTH, (float)CARD_HEIGHT
    };
    Rectangle destRect = {x + HERO_ART_X_OFFSET, cursorY, (float)CARD_WIDTH, (float)CARD_HEIGHT};
    DrawTexturePro(cardsTex, srcRect, destRect, (Vector2){0, 0}, 0.0f, WHITE);
  }

  // Hero-frame overlay
  if (resourceManagerHasTex(res, TEX_HERO_FRAME)) {
    Texture2D frameTex = resourceManagerTex(res, TEX_HERO_FRAME);
    Rectangle srcRect = {0, 0, (float)frameTex.width, (float)frameTex.height};
    Rectangle destRect = {x + HERO_ART_X_OFFSET, cursorY, (float)CARD_WIDTH, (float)CARD_HEIGHT};
    DrawTexturePro(frameTex, srcRect, destRect, (Vector2){0, 0}, 0.0f, WHITE);
  }

  cursorY += CARD_HEIGHT + SECTION_GAP;

  // Hero name
  const char *nameText = hero->name;
  Vector2 nameSize = measureText(res, TEXT_STYLE_BODY, nameText);
  drawText(res, TEXT_STYLE_BODY, nameText, x + (PANEL_WIDTH - nameSize.x) / 2, cursorY, WHITE);
  cursorY += 28 + SECTION_GAP;

  // Health bar
  float healthRatio =
    (player->health.max > 0) ? (float)player->health.current / (float)player->health.max : 0.0f;
  if (healthRatio < 0.0f) {
    healthRatio = 0.0f;
  }
  if (healthRatio > 1.0f) {
    healthRatio = 1.0f;
  }

  float barX = x + (PANEL_WIDTH - HEALTH_BAR_WIDTH) / 2;

  DrawRectangleRec((Rectangle){barX, cursorY, HEALTH_BAR_WIDTH, HEALTH_BAR_HEIGHT}, BAR_BG);
  DrawRectangleRec(
    (Rectangle){barX, cursorY, HEALTH_BAR_WIDTH * healthRatio, HEALTH_BAR_HEIGHT},
    healthBarColor(healthRatio)
  );

  char healthText[32];
  snprintf(healthText, sizeof(healthText), "%d/%d", player->health.current, player->health.max);
  Vector2 healthSize = measureText(res, TEXT_STYLE_LABEL, healthText);
  drawText(
    res,
    TEXT_STYLE_LABEL,
    healthText,
    barX + (HEALTH_BAR_WIDTH - healthSize.x) / 2,
    cursorY + 1,
    WHITE
  );

  cursorY += HEALTH_BAR_HEIGHT + SECTION_GAP;

  // Shield indicator
  if (player->shield.value > 0) {
    float shieldBarWidth = HEALTH_BAR_WIDTH * 0.6f;
    float barSX = x + (PANEL_WIDTH - shieldBarWidth) / 2;

    DrawRectangleRec((Rectangle){barSX, cursorY, shieldBarWidth, SHIELD_BAR_HEIGHT}, BAR_BG);
    DrawRectangleRec((Rectangle){barSX, cursorY, shieldBarWidth, SHIELD_BAR_HEIGHT}, SHIELD_BLUE);

    char shieldText[32];
    snprintf(shieldText, sizeof(shieldText), "Shield: %d", player->shield.value);
    Vector2 shieldSize = measureText(res, TEXT_STYLE_LABEL, shieldText);
    drawText(
      res,
      TEXT_STYLE_LABEL,
      shieldText,
      barSX + (shieldBarWidth - shieldSize.x) / 2,
      cursorY + 1,
      WHITE
    );

    cursorY += SHIELD_BAR_HEIGHT + SECTION_GAP;
  }

  // Gold display
  char goldText[32];
  snprintf(goldText, sizeof(goldText), "Gold: %d", player->gold.amount);
  Vector2 goldSize = measureText(res, TEXT_STYLE_LABEL, goldText);
  drawText(
    res, TEXT_STYLE_LABEL, goldText, x + (PANEL_WIDTH - goldSize.x) / 2, cursorY, COLOR_GOLD_BG
  );

  cursorY += 22 + SECTION_GAP;

  // Inventory
  const CardArray *items = &player->inventory.items;
  if (items->count > 0) {
    Vector2 invLabelSize = measureText(res, TEXT_STYLE_LABEL, "Inventory");
    drawText(
      res, TEXT_STYLE_LABEL, "Inventory", x + (PANEL_WIDTH - invLabelSize.x) / 2, cursorY, WHITE
    );
    cursorY += 18;

    float totalInvWidth = (float)items->count * ITEM_SIZE + (float)(items->count - 1) * ITEM_GAP;
    float invStartX = x + (PANEL_WIDTH - totalInvWidth) / 2;

    if (resourceManagerHasTex(res, TEX_CARDS)) {
      // Clip inventory to panel bounds
      BeginScissorMode((int)x, (int)cursorY, (int)PANEL_WIDTH, (int)ITEM_SIZE);
      Texture2D cardsTex = resourceManagerTex(res, TEX_CARDS);
      for (int i = 0; i < items->count; ++i) {
        const GameCard *item = &items->items[i];
        Rectangle itemSrc = {
          (float)item->spriteX, (float)item->spriteY, (float)item->spriteW, (float)item->spriteH
        };
        Rectangle itemDest = {
          invStartX + (float)i * (ITEM_SIZE + ITEM_GAP), cursorY, ITEM_SIZE, ITEM_SIZE
        };
        DrawTexturePro(cardsTex, itemSrc, itemDest, (Vector2){0, 0}, 0.0f, WHITE);
      }
      EndScissorMode();
    }
  }
}