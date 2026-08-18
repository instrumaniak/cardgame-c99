// src/screens/win_screen.c — Victory screen implementation
#include "screens/win_screen.h"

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

#define WIN_BTN_WIDTH 160.0f
#define WIN_BTN_HEIGHT 40.0f
#define WIN_BTN_GAP 20.0f

typedef struct {
  Screen base;
  GameHero hero;
  Account account;
  int goldEarned;
  int score;
  Button primaryBtn;
  Button mainMenuBtn;
} WinScreenState;

static void initButtonBounds(Button *primary, Button *mainMenu) {
  float totalBtnWidth = WIN_BTN_WIDTH * 2 + WIN_BTN_GAP;
  float btnX = (DESIGN_WIDTH - totalBtnWidth) / 2.0f;
  float btnY = DESIGN_HEIGHT * 0.65f;
  primary->bounds = (Rectangle){btnX, btnY, WIN_BTN_WIDTH, WIN_BTN_HEIGHT};
  mainMenu->bounds =
    (Rectangle){btnX + WIN_BTN_WIDTH + WIN_BTN_GAP, btnY, WIN_BTN_WIDTH, WIN_BTN_HEIGHT};
}

static void winScreenOnEnter(Screen *self) {
  WinScreenState *st = (WinScreenState *)self;

  addGold(&st->account, st->goldEarned);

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

static void winScreenOnExit(Screen *self) {
  (void)self;
}

static void winScreenUpdate(Screen *self, float dt) {
  (void)dt;
  WinScreenState *st = (WinScreenState *)self;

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

static void winScreenDraw(Screen *self) {
  WinScreenState *st = (WinScreenState *)self;

  if (st->base.res == NULL) {
    return;
  }

  ClearBackground(BLACK);

  drawWinOverlay(
    st->base.res,
    st->hero.name,
    st->goldEarned,
    st->account.gold,
    st->score,
    &st->primaryBtn,
    &st->mainMenuBtn,
    (float)DESIGN_WIDTH,
    (float)DESIGN_HEIGHT
  );
}

Screen *winScreenCreate(ResourceManager *res, Layout *layout, ScreenManager *sm) {
  WinScreenState *st = (WinScreenState *)calloc(1, sizeof(WinScreenState));
  if (st == NULL) {
    return NULL;
  }

  st->base.res = res;
  st->base.layout = layout;
  st->base.screenManager = sm;
  st->base.id = SCREEN_ID_WIN;
  st->base.onEnter = winScreenOnEnter;
  st->base.onExit = winScreenOnExit;
  st->base.update = winScreenUpdate;
  st->base.draw = winScreenDraw;
  st->base.setSelectedHero = NULL;

  accountInit(&st->account);

  return (Screen *)st;
}

void winScreenSetResult(
  Screen *self, const GameHero *hero, const Account *account, int goldEarned, int score
) {
  WinScreenState *st = (WinScreenState *)self;
  st->hero = *hero;
  accountFree(&st->account);
  accountCopy(&st->account, account);
  st->goldEarned = goldEarned;
  st->score = score;
}