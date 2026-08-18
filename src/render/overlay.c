// src/render/overlay.c — Win/Lose overlay drawing implementation
#include "render/overlay.h"

#include "core/colors.h"
#include "core/constants.h"
#include "core/typography.h"
#include "raylib.h"

#include <stdio.h>

#define OVERLAY_COLOR (Color){0, 0, 0, 150}
#define BTN_WIDTH 160.0f
#define BTN_HEIGHT 40.0f
#define BTN_GAP 20.0f
#define STAT_LINE_HEIGHT 30.0f

typedef struct {
  const char *title;
  Color titleColor;
  int displayGoldEarned;
} OverlayConfig;

static void drawOverlay(
  const ResourceManager *res,
  const OverlayConfig *config,
  const char *heroName,
  int totalGold,
  int score,
  Button *primaryBtn,
  Button *mainMenuBtn,
  float screenWidth,
  float screenHeight
) {
  DrawRectangleRec((Rectangle){0, 0, screenWidth, screenHeight}, OVERLAY_COLOR);

  Vector2 titleSize = measureText(res, TEXT_STYLE_TITLE, config->title);
  float titleX = (screenWidth - titleSize.x) / 2.0f;
  float titleY = screenHeight * 0.15f;
  drawText(res, TEXT_STYLE_TITLE, config->title, titleX, titleY, config->titleColor);

  float statY = titleY + titleSize.y + 30.0f;

  char buf[64];
  snprintf(buf, sizeof(buf), "Hero: %s", heroName);
  Vector2 sz = measureText(res, TEXT_STYLE_BODY, buf);
  drawText(res, TEXT_STYLE_BODY, buf, (screenWidth - sz.x) / 2.0f, statY, WHITE);
  statY += STAT_LINE_HEIGHT;

  snprintf(buf, sizeof(buf), "Gold Earned: %d", config->displayGoldEarned);
  sz = measureText(res, TEXT_STYLE_BODY, buf);
  drawText(res, TEXT_STYLE_BODY, buf, (screenWidth - sz.x) / 2.0f, statY, COLOR_GOLD_BG);
  statY += STAT_LINE_HEIGHT;

  snprintf(buf, sizeof(buf), "Total Gold: %d", totalGold);
  sz = measureText(res, TEXT_STYLE_BODY, buf);
  drawText(res, TEXT_STYLE_BODY, buf, (screenWidth - sz.x) / 2.0f, statY, COLOR_GOLD_BG);
  statY += STAT_LINE_HEIGHT;

  snprintf(buf, sizeof(buf), "Score: %d", score);
  sz = measureText(res, TEXT_STYLE_BODY, buf);
  drawText(res, TEXT_STYLE_BODY, buf, (screenWidth - sz.x) / 2.0f, statY, WHITE);
  statY += STAT_LINE_HEIGHT;

  float totalBtnWidth = BTN_WIDTH * 2 + BTN_GAP;
  float btnX = (screenWidth - totalBtnWidth) / 2.0f;
  float btnY = statY + 20.0f;

  primaryBtn->bounds = (Rectangle){btnX, btnY, BTN_WIDTH, BTN_HEIGHT};
  mainMenuBtn->bounds = (Rectangle){btnX + BTN_WIDTH + BTN_GAP, btnY, BTN_WIDTH, BTN_HEIGHT};

  Button *buttons[2] = {primaryBtn, mainMenuBtn};
  for (int i = 0; i < 2; ++i) {
    const Button *btn = buttons[i];
    Color bg = btn->hovered ? COLOR_BODY_GOLD : COLOR_BUTTON_GOLD;
    DrawRectangleRec(btn->bounds, bg);
    Vector2 ts = measureText(res, TEXT_STYLE_HEADING, btn->text);
    float tx = btn->bounds.x + (btn->bounds.width - ts.x) / 2.0f;
    float ty = btn->bounds.y + (btn->bounds.height - ts.y) / 2.0f;
    drawText(res, TEXT_STYLE_HEADING, btn->text, tx, ty, COLOR_BUTTON_TEXT);
  }
}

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
) {
  OverlayConfig config = {"Victory!", COLOR_GOLD_BG, goldEarned};
  drawOverlay(
    res, &config, heroName, totalGold, score, primaryBtn, mainMenuBtn, screenWidth, screenHeight
  );
}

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
) {
  OverlayConfig config = {"Defeat", COLOR_DEFEAT_RED, goldEarned};
  drawOverlay(
    res, &config, heroName, totalGold, score, primaryBtn, mainMenuBtn, screenWidth, screenHeight
  );
}