// src/screens/lose_screen.c — Defeat screen implementation
#include "screens/lose_screen.h"

#include "core/constants.h"
#include "core/components.h"
#include "core/screen.h"
#include "core/types.h"
#include "input/input.h"
#include "logic/account.h"
#include "raylib.h"
#include "render/overlay.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LOSE_BTN_WIDTH 160.0f
#define LOSE_BTN_HEIGHT 40.0f
#define LOSE_BTN_GAP 20.0f

typedef struct {
  Screen base;
  GameHero hero;
  Account account;
  int goldEarned;
  int score;
  Button primaryBtn;
  Button mainMenuBtn;
} LoseScreenState;

static void initButtonBounds(Button *primary, Button *mainMenu) {
  float totalBtnWidth = LOSE_BTN_WIDTH * 2 + LOSE_BTN_GAP;
  float btnX = (DESIGN_WIDTH - totalBtnWidth) / 2.0f;
  float btnY = DESIGN_HEIGHT * 0.65f;
  primary->bounds = (Rectangle){btnX, btnY, LOSE_BTN_WIDTH, LOSE_BTN_HEIGHT};
  mainMenu->bounds =
    (Rectangle){btnX + LOSE_BTN_WIDTH + LOSE_BTN_GAP, btnY, LOSE_BTN_WIDTH, LOSE_BTN_HEIGHT};
}

static void loseScreenOnEnter(Screen *self) {
  LoseScreenState *st = (LoseScreenState *)self;

  int halfGold = st->goldEarned / 2;
  addGold(&st->account, halfGold);

  char *json = saveAccount(&st->account);
  if (json != NULL) {
    FILE *saveFile = fopen("save.json", "w");
    if (saveFile != NULL) {
      fputs(json, saveFile);
      fclose(saveFile);
    }
    free(json);
  }

  snprintf(st->primaryBtn.text, sizeof(st->primaryBtn.text), "%s", "Play Again");
  st->primaryBtn.hovered = false;
  snprintf(st->mainMenuBtn.text, sizeof(st->mainMenuBtn.text), "%s", "Main Menu");
  st->mainMenuBtn.hovered = false;
  initButtonBounds(&st->primaryBtn, &st->mainMenuBtn);
}

static void loseScreenOnExit(Screen *self) {
  (void)self;
}

static void loseScreenUpdate(Screen *self, float dt) {
  (void)dt;
  LoseScreenState *st = (LoseScreenState *)self;

  if (st->base.layout == NULL) {
    return;
  }

  Vector2 mousePos = virtualMousePosition(st->base.layout);

  st->primaryBtn.hovered = CheckCollisionPointRec(mousePos, st->primaryBtn.bounds);
  st->mainMenuBtn.hovered = CheckCollisionPointRec(mousePos, st->mainMenuBtn.bounds);

  if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
    if (CheckCollisionPointRec(mousePos, st->primaryBtn.bounds)) {
      screenManagerSwitchTo(st->base.screenManager, SCREEN_ID_GAME);
    } else if (CheckCollisionPointRec(mousePos, st->mainMenuBtn.bounds)) {
      screenManagerSwitchTo(st->base.screenManager, SCREEN_ID_HOME);
    }
  }
}

static void loseScreenDraw(Screen *self) {
  LoseScreenState *st = (LoseScreenState *)self;

  if (st->base.res == NULL) {
    return;
  }

  ClearBackground(BLACK);

  int halfGold = st->goldEarned / 2;
  drawLoseOverlay(
    st->base.res,
    st->hero.name,
    halfGold,
    st->account.gold,
    st->score,
    &st->primaryBtn,
    &st->mainMenuBtn,
    (float)DESIGN_WIDTH,
    (float)DESIGN_HEIGHT
  );
}

Screen *loseScreenCreate(ResourceManager *res, Layout *layout, ScreenManager *sm) {
  LoseScreenState *st = (LoseScreenState *)calloc(1, sizeof(LoseScreenState));
  if (st == NULL) {
    return NULL;
  }

  st->base.res = res;
  st->base.layout = layout;
  st->base.screenManager = sm;
  st->base.id = SCREEN_ID_LOSE;
  st->base.onEnter = loseScreenOnEnter;
  st->base.onExit = loseScreenOnExit;
  st->base.update = loseScreenUpdate;
  st->base.draw = loseScreenDraw;
  st->base.setSelectedHero = NULL;

  accountInit(&st->account);

  return (Screen *)st;
}

void loseScreenSetResult(
  Screen *self, const GameHero *hero, const Account *account, int goldEarned, int score
) {
  LoseScreenState *st = (LoseScreenState *)self;
  st->hero = *hero;
  accountFree(&st->account);
  accountCopy(&st->account, account);
  st->goldEarned = goldEarned;
  st->score = score;
}