// src/render/card_draw.c — Card face-up and face-down drawing functions
#include "render/card_draw.h"

#include "core/colors.h"
#include "core/res_keys.h"
#include "core/typography.h"
#include "raylib.h"

static Color getBgColor(CardType type) {
  switch (type) {
  case CARD_TYPE_MONSTER:
    return COLOR_MONSTER_BG;
  case CARD_TYPE_HEAL:
    return COLOR_HEAL_BG;
  case CARD_TYPE_SHIELD:
    return COLOR_SHIELD_BG;
  case CARD_TYPE_GOLD:
    return COLOR_GOLD_BG;
  case CARD_TYPE_ITEM:
  case CARD_TYPE_DROP:
  case CARD_TYPE_BIOME:
    return COLOR_DARK_BG;
  case CARD_TYPE_PLACE:
    return COLOR_PLACE_BG;
  case CARD_TYPE_END_CARD:
    return COLOR_END_CARD_BG;
  default:
    return COLOR_DARK_BG;
  }
}

static const char *getFrameKey(CardType type) {
  switch (type) {
  case CARD_TYPE_MONSTER:
    return TEX_CARD_FRAME_PURPLE;
  case CARD_TYPE_HEAL:
    return TEX_CARD_FRAME_RED;
  case CARD_TYPE_SHIELD:
    return TEX_CARD_FRAME_GRAY;
  case CARD_TYPE_GOLD:
    return TEX_CARD_FRAME_YELLOW;
  case CARD_TYPE_ITEM:
  case CARD_TYPE_DROP:
  case CARD_TYPE_BIOME:
    return TEX_HERO_FRAME;
  case CARD_TYPE_PLACE:
    return TEX_CHEST_FRAME;
  case CARD_TYPE_END_CARD:
    return TEX_LIGHT_FRAME;
  default:
    return TEX_HERO_FRAME;
  }
}

void drawCard(
  const ResourceManager *res,
  const GameCard *card,
  float x,
  float y,
  float w,
  float h,
  bool revealed,
  float opacity
) {
  if (!revealed) {
    drawCardBack(res, x, y, w, h);
    return;
  }

  Color tint = WHITE;
  tint.a = (unsigned char)(opacity * 255.0f);

  // 1. Background fill
  DrawRectangleRec((Rectangle){x, y, w, h}, Fade(getBgColor(card->cardType), opacity));

  // 2. Card sprite from cards.png
  if (resourceManagerHasTex(res, TEX_CARDS) && card->spriteW > 0 && card->spriteH > 0) {
    Texture2D cardsTex = resourceManagerTex(res, TEX_CARDS);
    Rectangle srcRect = {
      (float)card->spriteX, (float)card->spriteY, (float)card->spriteW, (float)card->spriteH
    };

    // Center sprite within card with margin for frame
    float margin = 8.0f;
    float spriteAreaW = w - margin * 2;
    float spriteAreaH = h - margin * 2;
    float scale = spriteAreaW / card->spriteW < spriteAreaH / card->spriteH
                    ? spriteAreaW / card->spriteW
                    : spriteAreaH / card->spriteH;
    float spriteW = card->spriteW * scale;
    float spriteH = card->spriteH * scale;
    float spriteX = x + (w - spriteW) / 2.0f;
    float spriteY = y + (h - spriteH) / 2.0f;

    Rectangle dstRect = {spriteX, spriteY, spriteW, spriteH};
    DrawTexturePro(cardsTex, srcRect, dstRect, (Vector2){0, 0}, 0.0f, tint);
  }

  // 3. Frame overlay
  const char *frameKey = getFrameKey(card->cardType);
  if (resourceManagerHasTex(res, frameKey)) {
    Texture2D frameTex = resourceManagerTex(res, frameKey);
    Rectangle srcRect = {0, 0, (float)frameTex.width, (float)frameTex.height};
    Rectangle dstRect = {x, y, w, h};
    DrawTexturePro(frameTex, srcRect, dstRect, (Vector2){0, 0}, 0.0f, tint);
  }

  // 4. Card name at top
  if (card->name[0] != '\0') {
    drawText(res, TEXT_STYLE_LABEL, card->name, x + 4, y + 4, Fade(WHITE, opacity));
  }

  // 5. Card value at bottom
  const char *valueText = TextFormat("%d", card->value);
  Vector2 valueSize = measureText(res, TEXT_STYLE_CARD_STAT, valueText);
  drawTextOutlined(
    res,
    TEXT_STYLE_CARD_STAT,
    valueText,
    x + (w - valueSize.x) / 2,
    y + h - 18,
    Fade(WHITE, opacity),
    Fade(BLACK, opacity),
    1.0f
  );
}

void drawCardBack(const ResourceManager *res, float x, float y, float w, float h) {
  // Dark background
  DrawRectangleRec((Rectangle){x, y, w, h}, COLOR_DARK_BG);

  // Card-back overlay
  if (resourceManagerHasTex(res, TEX_CARD_BACK)) {
    Texture2D backTex = resourceManagerTex(res, TEX_CARD_BACK);
    Rectangle srcRect = {0, 0, (float)backTex.width, (float)backTex.height};
    Rectangle dstRect = {x, y, w, h};
    DrawTexturePro(backTex, srcRect, dstRect, (Vector2){0, 0}, 0.0f, WHITE);
  }
}